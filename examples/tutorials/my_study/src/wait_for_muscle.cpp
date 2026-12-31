/**
 * @file wait_for_muscle.cpp
 * @brief A step of a protocol that waits until the person contracts a muscle.
 */

#include "behaviortree_cpp/bt_factory.h"
#include "horus_bt/context.hpp"

#include "human_msgs/msg/muscle_activation_array.hpp"

#include <atomic>
#include <memory>
#include <stdexcept>
#include <string>

namespace my_study
{

/**
 * @brief Waits until the activation of a muscle is above a level, and fails when that takes too long.
 *
 * `<WaitForMuscle muscle="right_rectus_femoris" above="0.5" within="20"/>`
 */
class WaitForMuscle : public BT::StatefulActionNode
{
public:
  /**
   * @brief Check the settings, so that a wrong one is found before anything moves, and listen to the muscles.
   * @param name    Of the step.
   * @param config  Of the step.
   */
  WaitForMuscle(const std::string & name, const BT::NodeConfig & config)
  : BT::StatefulActionNode(name, config), context_(horus_bt::context(config))
  {
    if (
      !getInput("muscle", muscle_) || !getInput("above", above_) || !getInput("within", within_)) {
      throw std::invalid_argument("WaitForMuscle needs muscle=\"...\" and above=\"...\"");
    }
    using human_msgs::msg::Muscle;
    using human_msgs::msg::MuscleActivationArray;
    subscription_ = context_->node()->create_subscription<MuscleActivationArray>(
      "/human/emg/muscle_activation", 10,
      [reached = reached_, muscle = muscle_, above = above_](const MuscleActivationArray & msg) {
        for (const auto & one : msg.activations) {
          const std::string side = one.muscle.side == Muscle::SIDE_RIGHT ? "right_" : "left_";
          if (side + one.muscle.name == muscle && one.activation > above) {
            *reached = true;
          }
        }
      });
  }

  /**
   * @brief The settings, as the attributes of the step in the tree.
   * @return The ports.
   */
  static BT::PortsList providedPorts()
  {
    return {
      BT::InputPort<std::string>("muscle", "its name, such as right_rectus_femoris"),
      BT::InputPort<double>("above", "the activation, 1 at the maximum"),
      BT::InputPort<double>("within", 10.0, "the longest wait [s]")};
  }

  /**
   * @brief Begin to wait. What the muscle did before does not count.
   * @return RUNNING.
   */
  BT::NodeStatus onStart() override
  {
    *reached_ = false;
    since_ = steady_.now();
    return BT::NodeStatus::RUNNING;
  }

  /**
   * @brief Look again. The tree asks every 20 ms, so nothing here may wait.
   * @return SUCCESS when the muscle was above the level, FAILURE when it took too long.
   */
  BT::NodeStatus onRunning() override
  {
    if (*reached_) {
      return BT::NodeStatus::SUCCESS;
    }
    if ((steady_.now() - since_).seconds() > within_) {
      context_->problem = muscle_ + " was not contracted in time"; /* the operator reads this */
      return BT::NodeStatus::FAILURE;
    }
    return BT::NodeStatus::RUNNING;
  }

  /** @brief The protocol was stopped: there is nothing to undo. */
  void onHalted() override {}

private:
  std::shared_ptr<horus_bt::Context>
    context_;                                 /**< the ROS node, and where to say what went wrong */
  std::string muscle_;                        /**< its name */
  double above_{0.0};                         /**< the activation that counts */
  double within_{0.0};                        /**< the longest wait [s] */
  rclcpp::Clock steady_{RCL_STEADY_TIME};     /**< for the wait */
  rclcpp::Time since_{0, 0, RCL_STEADY_TIME}; /**< when it began */
  rclcpp::SubscriptionBase::SharedPtr subscription_; /**< to the activations */
  std::shared_ptr<std::atomic<bool>> reached_{
    std::make_shared<std::atomic<bool>>(false)}; /**< set by the subscription, in another thread */
};

}  // namespace my_study

BT_REGISTER_NODES(factory)
{
  factory.registerNodeType<my_study::WaitForMuscle>("WaitForMuscle");
}
