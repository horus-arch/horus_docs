/**
 * @file test_same_heading.cpp
 * @brief A knee that is bent by 1 rad, with a sensor on the shank whose heading is wrong by 0.3 rad.
 */

#include "gtest/gtest.h"
#include "horus_estimators/joint_angles_method.hpp"
#include "pluginlib/class_loader.hpp"
#include "tf2/LinearMath/Quaternion.hpp"

#include <cmath>
#include <iostream>
#include <string>

/**
 * @brief Load a method as HORUS does, and give it the two segments of the knee.
 * @param type  Name of the plugin.
 * @return The angles of the knee that it calculates: sagittal, frontal, transverse [rad].
 */
horus_estimators::JointAngles3 bentKnee(const std::string & type)
{
  pluginlib::ClassLoader<horus_estimators::JointAnglesMethod> loader(
    "horus_estimators", "horus_estimators::JointAnglesMethod");
  const auto method = loader.createSharedInstance(type);
  method->configure(std::make_shared<rclcpp_lifecycle::LifecycleNode>("test"), "method");
  method->body(
    {{"right_upper_leg", "right_lower_leg", {"sagittal", "frontal", "transverse"}, {1, 1, 1}}});

  const tf2::Vector3 side(0.0, 1.0, 0.0);
  const tf2::Vector3 up(0.0, 0.0, 1.0);
  human_msgs::msg::InertialSensorArray segments;
  for (const auto & [name, orientation] :
       {std::pair{"right_upper_leg", tf2::Quaternion(side, -0.4)},
        std::pair{"right_lower_leg", tf2::Quaternion(up, 0.3) * tf2::Quaternion(side, 0.6)}}) {
    human_msgs::msg::InertialSensor sensor;
    sensor.segment.name = name;
    sensor.orientation.x = orientation.x();
    sensor.orientation.y = orientation.y();
    sensor.orientation.z = orientation.z();
    sensor.orientation.w = orientation.w();
    segments.sensors.push_back(sensor);
  }
  return method->estimate(segments).at(0).value();
}

TEST(SameHeading, theHeadingDoesNotMatter)
{
  const auto angles = bentKnee("my_study/SameHeading");
  EXPECT_NEAR(angles[0], 1.0, 1e-6);
  EXPECT_NEAR(angles[1], 0.0, 1e-6);
  EXPECT_NEAR(angles[2], 0.0, 1e-6);
}

TEST(SameHeading, itMattersForTheUsualMethod)
{
  const auto angles = bentKnee("horus_estimators/SegmentDifference");
  EXPECT_GT(std::fabs(angles[1]) + std::fabs(angles[2]), 0.1);
  std::cout << "SegmentDifference: " << angles[0] << " " << angles[1] << " " << angles[2] << "\n";
}

/**
 * @brief Run the tests, with ROS for the node.
 * @param argc  Number of arguments.
 * @param argv  Arguments.
 * @return 0 when all passed.
 */
int main(int argc, char ** argv)
{
  testing::InitGoogleTest(&argc, argv);
  rclcpp::init(argc, argv);
  const int result = RUN_ALL_TESTS();
  rclcpp::shutdown();
  return result;
}
