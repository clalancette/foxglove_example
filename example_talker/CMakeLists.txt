cmake_minimum_required(VERSION 3.20)
project(example_talker)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(ament_cmake_ros REQUIRED)
find_package(example_msgs REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_components REQUIRED)

add_library(example_talker_library SHARED src/example_talker.cpp)
target_compile_definitions(example_talker_library PRIVATE "EXAMPLE_TALKER_BUILDING_LIBRARY")
target_include_directories(example_talker_library PRIVATE
  "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
  "$<INSTALL_INTERFACE:include/${PROJECT_NAME}>")
target_link_libraries(example_talker_library PRIVATE
  rclcpp::rclcpp
  rclcpp_components::component
  ${example_msgs_TARGETS}
)

install(
  TARGETS example_talker_library
  EXPORT export_${PROJECT_NAME}
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

rclcpp_components_register_node(example_talker_library
  PLUGIN "example_talker::ExampleTalker"
  EXECUTABLE example_talker
  EXECUTOR rclcpp::executors::SingleThreadedExecutor)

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

ament_export_include_directories(
  "include/${PROJECT_NAME}"
)
ament_export_libraries(
  example_talker
)
ament_export_targets(
  export_${PROJECT_NAME}
)

ament_package()
