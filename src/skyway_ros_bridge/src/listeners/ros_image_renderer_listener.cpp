//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#include <sensor_msgs/image_encodings.hpp>

#include "ros_image_renderer_listener.hpp"

namespace skyway_ros_bridge {
namespace listeners {

ROSImageRendererListener::ROSImageRendererListener(
    rclcpp::Logger logger, rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher)
    : logger_(std::move(logger)), publisher_(std::move(publisher)) {}

void ROSImageRendererListener::OnFrame(cv::Mat mat) {
    if (!publisher_) {
        RCLCPP_ERROR(logger_, "ROS publisher is not available.");
        return;
    }

    if (mat.empty()) {
        RCLCPP_WARN(logger_, "Received empty frame.");
        return;
    }

    sensor_msgs::msg::Image msg;
    msg.header.stamp = rclcpp::Clock(RCL_ROS_TIME).now();
    msg.height       = static_cast<uint32_t>(mat.rows);
    msg.width        = static_cast<uint32_t>(mat.cols);
    msg.encoding     = sensor_msgs::image_encodings::BGR8;
    msg.is_bigendian = false;
    msg.step         = static_cast<uint32_t>(mat.cols * mat.elemSize());
    msg.data.assign(mat.datastart, mat.dataend);
    publisher_->publish(msg);
}

}  // namespace listeners
}  // namespace skyway_ros_bridge
