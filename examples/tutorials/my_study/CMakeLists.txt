cmake_minimum_required(VERSION 3.16)
project(my_study)

find_package(ament_cmake REQUIRED)
find_package(horus_bt REQUIRED)
find_package(horus_calibration_core REQUIRED)
find_package(horus_estimators REQUIRED)
find_package(horus_generator_core REQUIRED)
find_package(human_msgs REQUIRED)
find_package(pluginlib REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)

# The plugins. Each one is exported to the package that loads it.
add_library(my_study SHARED src/swing.cpp src/mvc_mean.cpp src/same_heading.cpp)
ament_target_dependencies(my_study
  horus_calibration_core horus_estimators horus_generator_core pluginlib rclcpp_lifecycle)
pluginlib_export_plugin_description_file(horus_generator_core plugins.xml)      # the generator
pluginlib_export_plugin_description_file(horus_calibration_core plugins.xml)    # the calibration
pluginlib_export_plugin_description_file(horus_estimators plugins.xml)          # the joint angle method

# The step of a protocol. It is a plugin of BehaviorTree.CPP, in a library of its own.
add_library(my_study_steps SHARED src/wait_for_muscle.cpp)
target_compile_definitions(my_study_steps PRIVATE BT_PLUGIN_EXPORT)
ament_target_dependencies(my_study_steps horus_bt human_msgs)

install(TARGETS my_study my_study_steps DESTINATION lib)

# the sensor, the study, and a box that gives pulses
install(PROGRAMS scripts/emg_driver.py scripts/study.py scripts/pulse_box.py DESTINATION lib/${PROJECT_NAME})

# the setups, which the launcher offers with the others
install(DIRECTORY config trees setups DESTINATION share/${PROJECT_NAME})
ament_index_register_resource(horus_setups)

if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
  ament_add_gtest(test_same_heading test/test_same_heading.cpp)
  ament_target_dependencies(test_same_heading horus_estimators pluginlib)
endif()

ament_package()
