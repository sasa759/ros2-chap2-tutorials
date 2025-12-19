cmake_minimum_required(VERSION 3.8)
project(topic_demo)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(base_interfaces REQUIRED)  # 依赖base_interfaces包

add_executable(demo_talker src/demo_talker.cpp)
ament_target_dependencies(
  demo_talker 

  "rclcpp" 
  "std_msgs"
)
add_executable(demo_talker_stu src/demo_talker_stu.cpp)
ament_target_dependencies(
  demo_talker_stu 
  "rclcpp" 
  "std_msgs"
  "base_interfaces"
)

add_executable(demo_listener src/demo_listener.cpp)

ament_target_dependencies(
  demo_listener
  "rclcpp"
  "std_msgs"
)
add_executable(demo_listener_stu src/demo_listener_stu.cpp)
ament_target_dependencies(
  demo_listener_stu 
  "rclcpp" 
  "std_msgs"
  "base_interfaces"
)

install(TARGETS
   demo_talker
   demo_listener
   demo_talker_stu
   demo_listener_stu 
   DESTINATION lib/${PROJECT_NAME}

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
