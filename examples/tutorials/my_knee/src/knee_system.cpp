/**
 * @file knee_system.cpp
 * @brief The driver of the knee: a hardware interface of ros2_control with one joint in position.
 */

#include "hardware_interface/system_interface.hpp"
#include "motor_link.hpp"
#include "pluginlib/class_list_macros.hpp"
#include "rclcpp/logging.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <limits>
#include <string>
#include <thread>
#include <vector>

namespace my_knee
{

namespace
{
constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();
constexpr double kDegrees = 180.0 / M_PI; /**< of one radian */
constexpr double kSilent = 0.05; /**< the link is lost after this time without an answer [s] */
}  // namespace

/** @brief Drives the motor of the knee. */
class KneeSystem : public hardware_interface::SystemInterface
{
public:
  using CallbackReturn = hardware_interface::CallbackReturn; /**< result of a lifecycle step */
  using return_type = hardware_interface::return_type;       /**< result of a control cycle */

  /**
   * @brief Read the settings from the description of the device.
   * @param params  With the `ros2_control` part of the URDF.
   * @return ERROR when a setting is missing.
   */
  CallbackReturn on_init(
    const hardware_interface::HardwareComponentInterfaceParams & params) override
  {
    if (SystemInterface::on_init(params) != CallbackReturn::SUCCESS) {
      return CallbackReturn::ERROR;
    }
    const auto & joint = info_.joints.at(0);
    joint_ = joint.name;
    command_ = joint_ + "/position";
    try {
      address_ = info_.hardware_parameters.at("address");
      port_ = std::stoi(info_.hardware_parameters.at("port"));
      zero_ = std::stod(joint.parameters.at("zero"));
      sign_ = std::stod(joint.parameters.at("sign"));
    } catch (const std::exception &) {
      RCLCPP_ERROR(get_logger(), "it needs address, port, and the zero and sign of the joint");
      return CallbackReturn::ERROR;
    }
    return CallbackReturn::SUCCESS;
  }

  /**
   * @brief Open the link, and see that the motor answers. The motor stays off.
   * @return FAILURE when it does not answer.
   */
  CallbackReturn on_configure(const rclcpp_lifecycle::State & /* previous_state */) override
  {
    claimed_ = false;
    if (!link_.open(address_, port_) || !answers(Ask::OFF)) {
      RCLCPP_ERROR(get_logger(), "no motor answers at %s:%d", address_.c_str(), port_);
      return CallbackReturn::FAILURE;
    }
    return CallbackReturn::SUCCESS;
  }

  /* --8<-- [start:activate] */
  /**
   * @brief Clear the fault of the motor, and be ready to move from where the joint is.
   * @return FAILURE while the motor still has its fault.
   */
  CallbackReturn on_activate(const rclcpp_lifecycle::State & /* previous_state */) override
  {
    if (!answers(Ask::CLEAR) || !answers(Ask::OFF) || last_.fault) {
      RCLCPP_ERROR(get_logger(), "the motor still has its fault");
      return CallbackReturn::FAILURE;
    }
    set_command(command_, position());
    /* the next cycle needs an answer: nothing starts without a position */
    link_.send(Ask::OFF, 0.0F);
    on_ = true;
    return CallbackReturn::SUCCESS;
  }
  /* --8<-- [end:activate] */

  /**
   * @brief Switch the motor off. The link stays, and the joint is still measured.
   * @return SUCCESS.
   */
  CallbackReturn on_deactivate(const rclcpp_lifecycle::State & /* previous_state */) override
  {
    on_ = false;
    link_.send(Ask::OFF, 0.0F);
    return CallbackReturn::SUCCESS;
  }

  /**
   * @brief Called after read() or write() returned ERROR: motor off, link closed.
   * @return SUCCESS, so that the driver can be configured again.
   */
  CallbackReturn on_error(const rclcpp_lifecycle::State & previous_state) override
  {
    return on_cleanup(previous_state);
  }

  /**
   * @brief Close the link.
   * @return SUCCESS.
   */
  CallbackReturn on_cleanup(const rclcpp_lifecycle::State & /* previous_state */) override
  {
    on_ = claimed_ = false;
    link_.send(Ask::OFF, 0.0F);
    link_.close();
    return CallbackReturn::SUCCESS;
  }

  /* --8<-- [start:claim] */
  /**
   * @brief Remember whether a controller commands the joint. A joint that nobody commands gets no torque.
   * @param start  Interfaces that are taken.
   * @param stop   Interfaces that are given back. One that is in both goes on without a pause.
   * @return OK.
   */
  return_type perform_command_mode_switch(
    const std::vector<std::string> & start, const std::vector<std::string> & stop) override
  {
    const auto has = [this](const std::vector<std::string> & names) {
      return std::find(names.begin(), names.end(), command_) != names.end();
    };
    claimed_ = has(start) || (claimed_ && !has(stop));
    return return_type::OK;
  }
  /* --8<-- [end:claim] */

  /* --8<-- [start:loop] */
  /**
   * @brief Take the newest answer of the motor. It also runs while the motor is off.
   * @param period  Since the last cycle.
   * @return ERROR when the motor is silent.
   */
  return_type read(const rclcpp::Time & /* time */, const rclcpp::Duration & period) override
  {
    const auto answer = link_.receive();
    silent_ = answer ? 0.0 : silent_ + period.seconds();
    if (silent_ > kSilent) {
      RCLCPP_ERROR(get_logger(), "the motor does not answer any more");
      return return_type::ERROR;
    }
    if (answer) {
      last_ = *answer;
    }
    /* a value that did not arrive is "not a number", and never the old one */
    set_state(joint_ + "/position", answer ? position() : kNaN);
    set_state(joint_ + "/velocity", answer ? sign_ * answer->speed / kDegrees : kNaN);
    set_state(joint_ + "/effort", answer ? sign_ * answer->torque : kNaN);
    set_state("strap/force.z", answer ? static_cast<double>(answer->strap) : kNaN);
    if (!on_) {
      link_.send(Ask::OFF, 0.0F); /* it answers what it measures */
    }
    return return_type::OK;
  }

  /**
   * @brief Send the command.
   * @return DEACTIVATE when the motor has a fault: HORUS then stops, and a reset activates the driver again.
   */
  return_type write(const rclcpp::Time & /* time */, const rclcpp::Duration & /* period */) override
  {
    if (!on_) {
      return return_type::OK;
    }
    if (last_.fault) {
      RCLCPP_ERROR(get_logger(), "the motor has a fault");
      return return_type::DEACTIVATE;
    }
    const double target = get_command<double>(command_);
    const bool move = claimed_ && std::isfinite(target);
    link_.send(move ? Ask::MOVE : Ask::OFF, static_cast<float>(zero_ + sign_ * target * kDegrees));
    return return_type::OK;
  }
  /* --8<-- [end:loop] */

private:
  /* --8<-- [start:units] */
  /**
   * @brief The joint in HORUS: flexion is positive, and zero is straight.
   * @return Where it is [rad].
   */
  double position() const { return sign_ * (last_.angle - zero_) / kDegrees; }
  /* --8<-- [end:units] */

  /**
   * @brief Ask, and wait for the answer: only outside the control loop.
   * @param ask  What the motor has to do.
   * @return False when none came within 0.2 s.
   */
  bool answers(Ask ask)
  {
    link_.receive();
    link_.send(ask, 0.0F);
    for (int i = 0; i < 200; ++i) {
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
      if (const auto answer = link_.receive()) {
        last_ = *answer;
        silent_ = 0.0;
        return true;
      }
    }
    return false;
  }

  /* -- Settings, from the URDF ---------------- */
  std::string joint_;   /**< its name in HORUS */
  std::string command_; /**< what a controller commands: its position */
  std::string address_; /**< of the motor */
  int port_{0};         /**< of the motor */
  double zero_{0.0};    /**< what the encoder says when the knee is straight [deg] */
  double sign_{1.0};    /**< -1: the encoder counts extension as positive */

  /* -- State ---------------------------------- */
  MotorLink link_;
  Answer last_;         /**< the newest answer */
  double silent_{0.0};  /**< time since it [s] */
  bool on_{false};      /**< the driver is active */
  bool claimed_{false}; /**< a controller commands the joint */
};

}  // namespace my_knee

PLUGINLIB_EXPORT_CLASS(my_knee::KneeSystem, hardware_interface::SystemInterface)
