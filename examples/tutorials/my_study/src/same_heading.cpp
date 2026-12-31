/**
 * @file same_heading.cpp
 * @brief A method for the joint angles of the person that does not need the headings of the sensors.
 */

#include "horus_estimators/joint_angles_method.hpp"
#include "pluginlib/class_list_macros.hpp"
#include "tf2/LinearMath/Matrix3x3.hpp"

#include <algorithm>
#include <cmath>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace my_study
{

/**
 * @brief Takes the two segments of a joint as facing the same way, and measures only how they lean.
 *
 * The heading of an inertial sensor drifts, and iron in the floor bends it. How it leans comes from gravity, and stays
 * right. So the lower segment is turned about the vertical until its side axis points as that of the upper one.
 */
class SameHeading : public horus_estimators::JointAnglesMethod
{
public:
  /** @brief It has no settings. */
  void configure(
    const rclcpp_lifecycle::LifecycleNode::SharedPtr & /* node */,
    const std::string & /* name */) override
  {
  }

  /**
   * @brief Take the joints of the body.
   * @param joints  Every joint of the model.
   */
  void body(const std::vector<horus_estimators::BodyJoint> & joints) override { joints_ = joints; }

  /**
   * @brief Calculate the angles at one moment.
   * @param segments  The calibrated inertial sensors, each given for its segment.
   * @return For each joint its three angles, or nothing when one of its segments has no sensor.
   */
  std::vector<std::optional<horus_estimators::JointAngles3>> estimate(
    const human_msgs::msg::InertialSensorArray & segments) override
  {
    std::map<std::string, tf2::Quaternion> measured;
    for (const auto & sensor : segments.sensors) {
      const auto & q = sensor.orientation;
      const tf2::Quaternion orientation(q.x, q.y, q.z, q.w);
      if (std::isfinite(orientation.length2()) && orientation.length2() > 0.0) {
        measured[sensor.segment.name] = orientation.normalized();
      }
    }
    std::vector<std::optional<horus_estimators::JointAngles3>> angles;
    for (const auto & joint : joints_) {
      const auto parent = measured.find(joint.parent);
      const auto child = measured.find(joint.child);
      if (parent == measured.end() || child == measured.end()) {
        angles.emplace_back(std::nullopt);
        continue;
      }
      /* the lower segment, turned about the vertical, as the upper one sees it */
      const double apart = heading(parent->second) - heading(child->second);
      const tf2::Quaternion turn(tf2::Vector3(0.0, 0.0, 1.0), apart);
      const tf2::Matrix3x3 rotation(parent->second.inverse() * turn * child->second);
      /* taken apart into three hinges: about the side (y), the front (x) and the long axis (z) */
      const double sagittal = std::atan2(rotation[0][2], rotation[2][2]);
      const double frontal = std::asin(std::clamp(-rotation[1][2], -1.0, 1.0));
      const double transverse = std::atan2(rotation[1][0], rotation[1][1]);
      angles.emplace_back(horus_estimators::JointAngles3{
        joint.signs[0] * sagittal, joint.signs[1] * frontal, joint.signs[2] * transverse});
    }
    return angles;
  }

private:
  /**
   * @brief Where the side axis (y) of a segment points, seen from above. It stays level while a leg bends.
   * @param orientation  Of the segment.
   * @return The angle about the vertical [rad].
   */
  static double heading(const tf2::Quaternion & orientation)
  {
    const tf2::Matrix3x3 rotation(orientation);
    return std::atan2(-rotation[0][1], rotation[1][1]);
  }

  std::vector<horus_estimators::BodyJoint> joints_; /**< of the body */
};

}  // namespace my_study

PLUGINLIB_EXPORT_CLASS(my_study::SameHeading, horus_estimators::JointAnglesMethod)
