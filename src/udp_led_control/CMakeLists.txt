cmake_minimum_required(VERSION 3.8)
project(udp_led_control)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

add_executable(led_udp_bridge src/led_udp_bridge.cpp)
ament_target_dependencies(led_udp_bridge rclcpp std_msgs)

install(TARGETS
  led_udp_bridge
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
