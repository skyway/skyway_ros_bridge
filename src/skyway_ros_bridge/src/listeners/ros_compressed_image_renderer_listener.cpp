//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#include "ros_compressed_image_renderer_listener.hpp"

namespace skyway_ros_bridge {
namespace listeners {

ROSCompressedImageRendererListener::ROSCompressedImageRendererListener(
    rclcpp::Logger logger,
    rclcpp::Publisher<sensor_msgs::msg::CompressedImage>::SharedPtr publisher)
    : logger_(std::move(logger)), publisher_(std::move(publisher)) {}

void ROSCompressedImageRendererListener::OnFrame(cv::Mat mat) {
    if (!publisher_) {
        RCLCPP_ERROR(logger_, "ROS publisher is not available.");
        return;
    }

    if (mat.empty()) {
        RCLCPP_WARN(logger_, "Received empty frame.");
        return;
    }

    const auto stamp = rclcpp::Clock(RCL_ROS_TIME).now();

    std::vector<uint8_t> buffer;
    std::vector<int> params{cv::IMWRITE_JPEG_QUALITY, 80};
    if (!cv::imencode(".jpg", mat, buffer, params)) {
        RCLCPP_WARN(logger_, "Failed to encode frame to JPEG for compressed output.");
        return;
    }

    sensor_msgs::msg::CompressedImage msg;
    msg.header.stamp = stamp;
    msg.format       = "jpeg";
    msg.data         = std::move(buffer);
    publisher_->publish(msg);
}

}  // namespace listeners
}  // namespace skyway_ros_bridge
