/**
 * @file swing.cpp
 * @brief A generator that swings one joint around the place where it is.
 */

#include "horus_generator_core/generator.hpp"
#include "pluginlib/class_list_macros.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

namespace my_study
{

/** @brief Swings one joint around the place where it is, until it is cancelled. */
class Swing : public horus_generator_core::Generator
{
public:
  /**
   * @brief Read the settings of the behavior.
   * @param node  The node that hosts it.
   * @param name  Name of the behavior: its settings are the parameters `<name>.*`.
   */
  void configure(
    const rclcpp_lifecycle::LifecycleNode::SharedPtr & node, const std::string & name) override
  {
    joint_ = node->declare_parameter<std::string>(name + ".joint");
    wanted_ = node->declare_parameter(name + ".amplitude", 0.1);
    period_ = node->declare_parameter(name + ".period", 3.0);
    if (period_ <= 0.0) {
      throw std::invalid_argument("period must be more than 0");
    }
  }

  /**
   * @brief Begin from where the joint is, so that nothing jumps.
   * @param now  Position and velocity of the joints.
   */
  void start(const horus_generator_core::JointStates & now) override
  {
    middle_ = now.at(joint_).position;
    amplitude_ = 0.0; /* it grows */
    time_ = 0.0;
  }

  /**
   * @brief The next command.
   * @param period  Time since the last call [s].
   * @return The position of the joint.
   */
  horus_generator_core::JointCommands update(
    const horus_generator_core::Measurements & /* now */, double period) override
  {
    time_ += period;
    const double step = kGrowth * period;
    amplitude_ += std::clamp(wanted_ - amplitude_, -step, step);
    return {{joint_, "position", middle_ + amplitude_ * std::sin(2.0 * M_PI * time_ / period_)}};
  }

  /**
   * @brief What may be set while it runs.
   * @return One input, the amplitude [rad].
   */
  std::vector<std::string> inputs() const override { return {"amplitude"}; }

  /**
   * @brief Refuse a value before anything changes. HORUS asks this first, also before the behavior starts.
   * @param input  One of inputs().
   * @param value  The amplitude that somebody wants [rad].
   */
  void check(const std::string & input, double value) const override
  {
    if (input != "amplitude" || value < 0.0 || value > 0.3) {
      throw std::invalid_argument("amplitude goes from 0 to 0.3 rad");
    }
  }

  /**
   * @brief Set the amplitude. The swing grows or shrinks to it little by little.
   * @param input  One of inputs().
   * @param value  The new amplitude [rad].
   */
  void set(const std::string & input, double value, double /* duration */) override
  {
    check(input, value);
    wanted_ = value;
  }

private:
  static constexpr double kGrowth = 0.05; /**< largest change of the amplitude [rad/s] */

  std::string joint_;     /**< the joint that swings */
  double wanted_{0.0};    /**< the amplitude that was set [rad] */
  double amplitude_{0.0}; /**< the amplitude now, to each side of the middle [rad] */
  double period_{1.0};    /**< of one swing [s] */
  double middle_{0.0};    /**< where the joint was at the start [rad] */
  double time_{0.0};      /**< since the start [s] */
};

}  // namespace my_study

PLUGINLIB_EXPORT_CLASS(my_study::Swing, horus_generator_core::Generator)
