cmake_minimum_required(VERSION 3.5)
project(pid_tracing)

set(CMAKE_PREFIX_PATH /unitree/module/graph_pid_ws/install/unitree_interfaces/share/unitree_interfaces/cmake/)

# Default to C99
if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -O3)   # -O3 增加优化
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)

find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED) 
find_package(nav_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_msgs REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)

# 自定义
find_package(graph_msg REQUIRED)
find_package(unitree_interfaces REQUIRED)
find_package(unitree_go REQUIRED)

# 添加头文件
include_directories(
  include/pid_tracing
) 

add_executable(pid_tracing src/pid_control.cpp)
ament_target_dependencies(
    pid_tracing 
    rclcpp 
    std_msgs
    nav_msgs
    geometry_msgs
    tf2
    tf2_ros
    tf2_msgs
    tf2_geometry_msgs
    graph_msg
    unitree_interfaces
)

add_executable(go2_pid_tracing src/go2_pid_control.cpp)
ament_target_dependencies(
    go2_pid_tracing 
    rclcpp 
    std_msgs
    nav_msgs
    geometry_msgs
    tf2
    tf2_ros
    tf2_msgs
    tf2_geometry_msgs
    graph_msg
    unitree_go
)

add_executable(remote_add_point src/remote_add_point.cpp)
ament_target_dependencies(
    remote_add_point 
    rclcpp 
    std_msgs
    nav_msgs
    unitree_interfaces
)

add_executable(print_remote src/print_remote.cpp)
ament_target_dependencies(
    print_remote 
    rclcpp 
    std_msgs
    nav_msgs
    unitree_interfaces
)

add_executable(tocharge src/tocharge.cpp)
ament_target_dependencies(
    tocharge 
    rclcpp 
    std_msgs
    nav_msgs
    tf2
    tf2_ros
    tf2_msgs
    tf2_geometry_msgs
    graph_msg
    unitree_interfaces
)

install(TARGETS
    go2_pid_tracing
    pid_tracing
    print_remote
    remote_add_point
    tocharge
    DESTINATION lib/${PROJECT_NAME}
)  

# Install launch files.    launch config msg
install(DIRECTORY
  launch configs 
  DESTINATION share/${PROJECT_NAME}
)


if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # uncomment the line when a copyright and license is not present in all source files
  #set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # uncomment the line when this package is not in a git repo
  #set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
