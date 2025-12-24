//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_ROS_BRIDGE__LISTENERS_DATA_STREAM_FORWARD_LISTENER_HPP_
#define SKYWAY_ROS_BRIDGE__LISTENERS_DATA_STREAM_FORWARD_LISTENER_HPP_

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>

#include <skyway/core/stream/remote/data_stream.hpp>

namespace skyway_ros_bridge {
namespace listeners {

class DataStreamForwardListener : public skyway::core::stream::remote::RemoteDataStream::Listener {
public:
    DataStreamForwardListener(rclcpp::Logger logger,
                              rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher);

    void OnData(const std::string& data) override;
    void OnDataBuffer(const uint8_t* data, size_t length) override;

private:
    rclcpp::Logger logger_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
};

}  // namespace listeners
}  // namespace skyway_ros_bridge

#endif  // SKYWAY_ROS_BRIDGE__LISTENERS_DATA_STREAM_FORWARD_LISTENER_HPP_
