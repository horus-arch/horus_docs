cmake_minimum_required(VERSION 3.16)
project(my_knee)

find_package(ament_cmake REQUIRED)
find_package(hardware_interface REQUIRED)
find_package(pluginlib REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)

# the driver, a plugin that ros2_control loads
add_library(my_knee SHARED src/knee_system.cpp)
ament_target_dependencies(my_knee hardware_interface pluginlib rclcpp rclcpp_lifecycle)
pluginlib_export_plugin_description_file(hardware_interface my_knee_plugins.xml)
install(TARGETS my_knee DESTINATION lib)

# what stands for the motor, to try the driver without it
install(PROGRAMS scripts/knee_firmware.py DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY urdf config setups trees DESTINATION share/${PROJECT_NAME})
ament_index_register_resource(horus_setups)
ament_package()
