cmake_minimum_required(VERSION 3.5)
project(template_matching)

# Default to C99
if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -O3)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)

# add after
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED) 
find_package(PCL REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_msgs REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(OpenCV REQUIRED)

# 自定义消息
find_package(lio_sam_ros2 REQUIRED)

# 找到自定义消息功能包
find_package(unitree_interfaces REQUIRED)
find_package(graph_msg REQUIRED)

# add after
include_directories(
  include/template_matching   # add hpp
  # ${PROJECT_SOURCE_DIR}
  # ${EIGEN3_INCLUDE_DIR}
  ${PCL_INCLUDE_DIRS}
)

link_directories(${PCL_LIBRARY_DIRS})
add_definitions(${PCL_DEFINITIONS})
add_executable(template_match src/template_match.cpp)
ament_target_dependencies(
    template_match 
    rclcpp 
    std_msgs
    PCL
    nav_msgs
    sensor_msgs
    geometry_msgs
    tf2 
    tf2_msgs 
    tf2_geometry_msgs 
    lio_sam_ros2
    unitree_interfaces
    graph_msg
)
  
target_link_libraries(template_match ${PCL_LIBRARIES})
install(TARGETS
    template_match
    DESTINATION lib/${PROJECT_NAME}
  )  

# save_pcd node
add_executable(save_pcd src/save_pcd.cpp)
ament_target_dependencies(
    save_pcd 
    rclcpp 
    std_msgs
    PCL
    nav_msgs
    sensor_msgs
    geometry_msgs
    tf2 
    tf2_ros
    tf2_msgs 
    tf2_geometry_msgs 
    lio_sam_ros2
)
  
target_link_libraries(save_pcd ${PCL_LIBRARIES})
install(TARGETS
    save_pcd
    DESTINATION lib/${PROJECT_NAME}
  )  

# imageProjection_toall.cpp
add_executable(imageProjection_toall src/imageProjection_toall.cpp)
ament_target_dependencies(
    imageProjection_toall 
    rclcpp 
    std_msgs
    PCL
    nav_msgs
    sensor_msgs
    geometry_msgs
    tf2 
    tf2_ros
    tf2_msgs 
    tf2_geometry_msgs 
    lio_sam_ros2
    OpenCV
)
  
target_link_libraries(imageProjection_toall ${PCL_LIBRARIES})
install(TARGETS
    imageProjection_toall
    DESTINATION lib/${PROJECT_NAME}
  )  

# Install launch files.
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