cmake_minimum_required(VERSION 3.8)
project(system_monitor)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -Wshadow)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(monitor_interfaces REQUIRED)

add_executable(data_collector src/data_collector.cpp)
ament_target_dependencies(data_collector
  rclcpp
  monitor_interfaces
)

add_executable(data_filter src/data_filter.cpp)
ament_target_dependencies(data_filter
  rclcpp
  monitor_interfaces
)

add_executable(watchdog src/watchdog.cpp)
ament_target_dependencies(watchdog
  rclcpp
  monitor_interfaces
)

install(TARGETS
  data_collector
  data_filter
  watchdog
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
  launch
  config
  DESTINATION share/${PROJECT_NAME}/
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
