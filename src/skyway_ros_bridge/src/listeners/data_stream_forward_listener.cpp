//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#include "data_stream_forward_listener.hpp"

namespace skyway_ros_bridge {
namespace listeners {

DataStreamForwardListener::DataStreamForwardListener(
    rclcpp::Logger logger, rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher)
    : logger_(std::move(logger)), publisher_(std::move(publisher)) {}

void DataStreamForwardListener::OnData(const std::string& data) {
    auto msg = std_msgs::msg::String();
    msg.data = data;
    publisher_->publish(msg);
}

void DataStreamForwardListener::OnDataBuffer(const uint8_t*, size_t) {
    RCLCPP_WARN(logger_, "Data buffer received, but not handled.");
}

}  // namespace listeners
}  // namespace skyway_ros_bridge
