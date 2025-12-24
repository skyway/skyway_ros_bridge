//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#include <cstdio>
#include <rclcpp/rclcpp.hpp>

#include "skyway_ros_bridge.hpp"

int main(int argc, char *argv[]) {
    setvbuf(stdout, NULL, _IONBF, BUFSIZ);
    rclcpp::init(argc, argv);

    auto node = std::make_shared<skyway_ros_bridge::SkyWayROSBridge>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
