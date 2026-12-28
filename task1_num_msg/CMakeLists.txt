cmake_minimum_required(VERSION 3.8)
project(task1_num_msg)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

# 把 msg/NumPair.msg 编译成 C++ 头文件和类型支持库
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/NumPair.msg"
  DEPENDENCIES std_msgs
)

# 取得本包消息的 C++ 类型支持目标（Jazzy 官方推荐写法）
rosidl_get_typesupport_target(cpp_typesupport_target ${PROJECT_NAME} rosidl_typesupport_cpp)

# 发布方节点
add_executable(num_publisher src/num_publisher.cpp)
target_link_libraries(num_publisher "${cpp_typesupport_target}")
ament_target_dependencies(num_publisher rclcpp std_msgs)

# 订阅方节点
add_executable(num_subscriber src/num_subscriber.cpp)
target_link_libraries(num_subscriber "${cpp_typesupport_target}")
ament_target_dependencies(num_subscriber rclcpp std_msgs)

# 安装到 install/lib/task1_num_msg，ros2 run 才找得到
install(TARGETS
  num_publisher
  num_subscriber
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
