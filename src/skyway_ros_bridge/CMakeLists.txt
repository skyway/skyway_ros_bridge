cmake_minimum_required(VERSION 3.8)
project(skyway_ros_bridge)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(skyway_ros_bridge_msgs REQUIRED)
find_package(OpenCV REQUIRED)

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

add_library( skyway-linux-core STATIC IMPORTED )
set_target_properties( skyway-linux-core
  PROPERTIES
  IMPORTED_LOCATION
  ${CMAKE_CURRENT_SOURCE_DIR}/libs/libskyway-linux-core.a)

add_library( skyway-linux-room STATIC IMPORTED )
set_target_properties( skyway-linux-room
  PROPERTIES
  IMPORTED_LOCATION
  ${CMAKE_CURRENT_SOURCE_DIR}/libs/libskyway-linux-room.a)

add_executable(skyway
  src/main.cpp
  src/skyway_ros_bridge.cpp
  src/bridge_resource_manager.cpp
  src/listeners/room_event_listener.cpp
  src/listeners/data_stream_forward_listener.cpp
  src/listeners/ros_image_renderer_listener.cpp
  src/listeners/ros_compressed_image_renderer_listener.cpp
  src/utils/converter.cpp
)
ament_target_dependencies(skyway
  rclcpp
  std_msgs
  sensor_msgs
  skyway_ros_bridge_msgs)

target_compile_definitions(skyway PRIVATE 
  WEBRTC_LINUX=1
  WEBRTC_POSIX=1
  SKYWAY_ENABLE_OPENCV=1
)
target_include_directories(skyway SYSTEM PRIVATE 
  ${CMAKE_CURRENT_SOURCE_DIR}/deps/linux-sdk/include/external/libmediasoupclient/include
  ${CMAKE_CURRENT_SOURCE_DIR}/deps/linux-sdk/include/external/libsdptransform
  ${CMAKE_CURRENT_SOURCE_DIR}/deps/linux-sdk/include/external/libwebrtc
  ${CMAKE_CURRENT_SOURCE_DIR}/deps/linux-sdk/include/external/libskyway/include
  ${CMAKE_CURRENT_SOURCE_DIR}/deps/linux-sdk/include/external/libwebrtc/third_party/abseil-cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/deps/linux-sdk/include/external/libwebrtc/third_party/boringssl/src/include
  ${CMAKE_CURRENT_SOURCE_DIR}/deps/linux-sdk/include/external/boost
  ${CMAKE_CURRENT_SOURCE_DIR}/deps/linux-sdk/include
  ${OpenCV_INCLUDE_DIRS}
)
target_link_libraries(skyway
  skyway-linux-room
  skyway-linux-core
  ${OpenCV_LIBS}
  pthread
  atomic
  avcodec
  avutil
  swscale
  X11
  glib-2.0
  gio-2.0
  gobject-2.0
  dl)

install(TARGETS skyway DESTINATION lib/${PROJECT_NAME})

ament_package()
