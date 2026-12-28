cmake_minimum_required(VERSION 3.8)
project(task2_count_action)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(action_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "action/CountUp.action"
  DEPENDENCIES action_msgs
)

rosidl_get_typesupport_target(cpp_typesupport_target ${PROJECT_NAME} rosidl_typesupport_cpp)

add_executable(count_up_server src/count_up_server.cpp)
target_link_libraries(count_up_server "${cpp_typesupport_target}")
ament_target_dependencies(count_up_server rclcpp rclcpp_action action_msgs)

add_executable(count_up_client src/count_up_client.cpp)
target_link_libraries(count_up_client "${cpp_typesupport_target}")
ament_target_dependencies(count_up_client rclcpp rclcpp_action action_msgs)

install(TARGETS
  count_up_server
  count_up_client
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
