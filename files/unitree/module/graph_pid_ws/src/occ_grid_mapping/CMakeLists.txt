cmake_minimum_required(VERSION 3.5)
project(occ_grid_mapping)

# Default to C99
if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()

# Default to C++14 --> C++ 17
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
find_package(nav_msgs REQUIRED)
find_package(message_filters REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_msgs REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(PCL REQUIRED)
find_package(Eigen3 REQUIRED)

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

# add after
include_directories(
  ${PROJECT_SOURCE_DIR}
  ${PROJECT_SOURCE_DIR}/include   # add hpp
  ${EIGEN3_INCLUDE_DIR}
  ${PCL_INCLUDE_DIRS}
  )  

link_directories(${PCL_LIBRARY_DIRS})
add_definitions(${PCL_DEFINITIONS})
add_executable(CloudToScan src/cloud_to_scan.cpp)
ament_target_dependencies(
  CloudToScan 
  rclcpp 
  nav_msgs 
  message_filters 
  sensor_msgs 
  geometry_msgs 
  tf2 
  tf2_msgs 
  tf2_geometry_msgs 
  Eigen3)
# target_link_libraries(CloudToScan ${EIGEN3_LIBS} ${PCL_LIBRARIES})
target_link_libraries(CloudToScan ${PCL_LIBRARIES})
install(TARGETS
  CloudToScan
  DESTINATION lib/${PROJECT_NAME}
)


link_directories(${PCL_LIBRARY_DIRS})
add_definitions(${PCL_DEFINITIONS})
add_executable(mapgrid src/gridmap.cpp)
ament_target_dependencies(
  mapgrid 
  rclcpp 
  nav_msgs 
  message_filters 
  sensor_msgs 
  geometry_msgs 
  tf2 
  tf2_msgs 
  tf2_geometry_msgs 
  Eigen3)
# target_link_libraries(mapgrid ${EIGEN3_LIBS} ${PCL_LIBRARIES})
target_link_libraries(mapgrid ${PCL_LIBRARIES})
install(TARGETS
  mapgrid
  DESTINATION lib/${PROJECT_NAME}
)

# Install launch files.
install(DIRECTORY
  launch config
  DESTINATION share/${PROJECT_NAME}
)
