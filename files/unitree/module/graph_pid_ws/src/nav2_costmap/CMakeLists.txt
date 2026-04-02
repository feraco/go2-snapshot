cmake_minimum_required(VERSION 3.5)
project(nav2_costmap)

# Default to C99
if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -pthread -O3)
endif()



# # add after
# include_directories(
#   ${PROJECT_SOURCE_DIR}
#   ${PROJECT_SOURCE_DIR}/include   # add hpp
#   ${EIGEN3_INCLUDE_DIR}
#   ${PCL_INCLUDE_DIRS}
#   )  

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(message_filters REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclpy REQUIRED)
find_package(std_srvs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(map_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_msgs REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(PCL REQUIRED)
find_package(Eigen3 REQUIRED)


include_directories(
  include/nav2_costmap
)

rosidl_generate_interfaces(${PROJECT_NAME} "msg/CostMap.msg"  DEPENDENCIES std_msgs sensor_msgs std_srvs nav_msgs)

add_executable(${PROJECT_NAME}_inflation_layer src/inflation_layer.cpp)
rosidl_target_interfaces(${PROJECT_NAME}_inflation_layer ${PROJECT_NAME} "rosidl_typesupport_cpp")
ament_target_dependencies(${PROJECT_NAME}_inflation_layer rclcpp rclpy  std_msgs sensor_msgs nav_msgs map_msgs
message_filters  
geometry_msgs 
tf2 
tf2_msgs
std_msgs 
tf2_geometry_msgs 
Eigen3
PCL)

add_executable(${PROJECT_NAME}_static_layer src/static_layer.cpp)
rosidl_target_interfaces(${PROJECT_NAME}_static_layer ${PROJECT_NAME} "rosidl_typesupport_cpp")
ament_target_dependencies(${PROJECT_NAME}_static_layer rclcpp rclpy  std_msgs sensor_msgs nav_msgs map_msgs
message_filters  
geometry_msgs 
tf2 
tf2_msgs
std_msgs 
tf2_geometry_msgs 
Eigen3
PCL)

add_executable(${PROJECT_NAME}_collision_checker src/collision_checker.cpp)
ament_target_dependencies(${PROJECT_NAME}_collision_checker rclcpp rclpy  std_msgs sensor_msgs nav_msgs map_msgs
message_filters  
geometry_msgs 
tf2 
tf2_msgs
std_msgs 
tf2_geometry_msgs 
Eigen3
PCL)
rosidl_target_interfaces(${PROJECT_NAME}_collision_checker ${PROJECT_NAME} "rosidl_typesupport_cpp")

link_directories(${PCL_LIBRARY_DIRS})
add_definitions(${PCL_DEFINITIONS})
add_executable(CloudToScanForCostmap src/cloud_to_scan_for_costmap.cpp)
ament_target_dependencies(
  CloudToScanForCostmap 
  rclcpp 
  nav_msgs 
  message_filters 
  sensor_msgs 
  geometry_msgs 
  tf2 
  tf2_msgs
  std_msgs 
  tf2_geometry_msgs 
  Eigen3)


target_link_libraries(CloudToScanForCostmap ${PCL_LIBRARIES})
install(TARGETS
CloudToScanForCostmap
  DESTINATION lib/${PROJECT_NAME}
)



install(
  DIRECTORY launch config
  DESTINATION share/${PROJECT_NAME}/
)

install(
  TARGETS ${PROJECT_NAME}_inflation_layer
  DESTINATION lib/${PROJECT_NAME}
)

install(
  TARGETS ${PROJECT_NAME}_collision_checker
  DESTINATION lib/${PROJECT_NAME}
)

install(
  TARGETS ${PROJECT_NAME}_static_layer
  DESTINATION lib/${PROJECT_NAME}
)

install(
  DIRECTORY "include/"
  DESTINATION include
)

ament_export_include_directories(include)

# find dependencies
find_package(ament_cmake REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)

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
