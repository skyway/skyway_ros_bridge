cmake_minimum_required(VERSION 3.8)
project(skyway_ros_bridge_msgs)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)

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

rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/Member.msg"
  "msg/Publication.msg"
  "msg/Room.msg"
  "msg/RoomEvent.msg"
  "msg/Subscription.msg"
  "srv/GetCurrentRoom.srv"
  "srv/JoinRoom.srv"
  "srv/LeaveRoom.srv"
  "srv/PublishDataStreamToSkyway.srv"
  "srv/PublishDataTopicFromSkyway.srv"
  "srv/PublishImageTopicFromSkyway.srv"
  "srv/PublishVideoStreamToSkywayByImage.srv"
  "srv/PublishVideoStreamToSkywayByRtp.srv"
  "srv/UnpublishStream.srv"
  "srv/UnpublishTopic.srv"
  DEPENDENCIES
)


ament_package()
