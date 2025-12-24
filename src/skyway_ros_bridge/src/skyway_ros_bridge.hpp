//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_ROS_BRIDGE__SKYWAY_ROS_BRIDGE_HPP_
#define SKYWAY_ROS_BRIDGE__SKYWAY_ROS_BRIDGE_HPP_

#include <fmt/core.h>
#include <rclcpp/publisher_base.hpp>
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/compressed_image.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <std_msgs/msg/string.hpp>

#include <skyway/core/stream/local/data_stream.hpp>
#include <skyway/media/opencv/opencv_capturer_video_source.hpp>
#include <skyway/media/opencv/opencv_video_renderer.hpp>
#include <skyway/media/stream_factory.hpp>
#include <skyway/room/p2p/p2p_room.hpp>

#include <skyway_ros_bridge_msgs/srv/get_current_room.hpp>
#include <skyway_ros_bridge_msgs/srv/join_room.hpp>
#include <skyway_ros_bridge_msgs/srv/leave_room.hpp>
#include <skyway_ros_bridge_msgs/srv/publish_data_stream_to_skyway.hpp>
#include <skyway_ros_bridge_msgs/srv/publish_data_topic_from_skyway.hpp>
#include <skyway_ros_bridge_msgs/srv/publish_image_topic_from_skyway.hpp>
#include <skyway_ros_bridge_msgs/srv/publish_video_stream_to_skyway_by_image.hpp>
#include <skyway_ros_bridge_msgs/srv/publish_video_stream_to_skyway_by_rtp.hpp>
#include <skyway_ros_bridge_msgs/srv/unpublish_stream.hpp>
#include <skyway_ros_bridge_msgs/srv/unpublish_topic.hpp>

#include "bridge_resource_manager.hpp"
#include "listeners/room_event_listener.hpp"

namespace skyway_ros_bridge {

namespace srv = skyway_ros_bridge_msgs::srv;

class SkyWayROSBridge : public rclcpp::Node {
public:
    SkyWayROSBridge();
    ~SkyWayROSBridge();

private:
    void CreateServices();

    void HandleJoinRoomRequest(const std::shared_ptr<srv::JoinRoom::Request> request,
                               const std::shared_ptr<srv::JoinRoom::Response> response);

    void HandleGetCurrentRoomRequest(const std::shared_ptr<srv::GetCurrentRoom::Request> request,
                                     const std::shared_ptr<srv::GetCurrentRoom::Response> response);

    void HandleLeaveRoomRequest(const std::shared_ptr<srv::LeaveRoom::Request> request,
                                const std::shared_ptr<srv::LeaveRoom::Response> response);

    void HandlePublishDataStreamToSkywayRequest(
        const std::shared_ptr<srv::PublishDataStreamToSkyway::Request> request,
        const std::shared_ptr<srv::PublishDataStreamToSkyway::Response> response);

    void HandlePublishDataTopicFromSkywayRequest(
        const std::shared_ptr<srv::PublishDataTopicFromSkyway::Request> request,
        const std::shared_ptr<srv::PublishDataTopicFromSkyway::Response> response);

    void HandlePublishImageTopicFromSkywayRequest(
        const std::shared_ptr<srv::PublishImageTopicFromSkyway::Request> request,
        const std::shared_ptr<srv::PublishImageTopicFromSkyway::Response> response);

    void HandlePublishVideoStreamToSkywayByImageRequest(
        const std::shared_ptr<srv::PublishVideoStreamToSkywayByImage::Request> request,
        const std::shared_ptr<srv::PublishVideoStreamToSkywayByImage::Response> response);

    void HandlePublishVideoStreamToSkywayByRtpRequest(
        const std::shared_ptr<srv::PublishVideoStreamToSkywayByRtp::Request> request,
        const std::shared_ptr<srv::PublishVideoStreamToSkywayByRtp::Response> response);

    void HandleUnpublishStreamRequest(
        const std::shared_ptr<srv::UnpublishStream::Request> request,
        const std::shared_ptr<srv::UnpublishStream::Response> response);

    void HandleUnpublishTopicRequest(const std::shared_ptr<srv::UnpublishTopic::Request> request,
                                     const std::shared_ptr<srv::UnpublishTopic::Response> response);

    void ForwardDataMessageToStream(
        std::shared_ptr<skyway::core::stream::local::LocalDataStream> stream,
        const std_msgs::msg::String::SharedPtr msg);

    void ForwardImageMessageToCapturer(
        std::shared_ptr<skyway::media::opencv::OpenCVCapturerVideoSource> capturer,
        const sensor_msgs::msg::Image::SharedPtr msg);

    void ForwardCompressedImageMessageToCapturer(
        std::shared_ptr<skyway::media::opencv::OpenCVCapturerVideoSource> capturer,
        const sensor_msgs::msg::CompressedImage::SharedPtr msg);

    std::shared_ptr<skyway::room::interface::RoomPublication> GetRoomPublicationById(
        const std::string publication_id) const;

    BridgeResourceManager bridge_resource_manager_;
    std::vector<rclcpp::ServiceBase::SharedPtr> services_;

    bool is_context_initialized_     = false;
    bool is_rtp_input_video_enabled_ = false;
    std::shared_ptr<skyway::room::p2p::P2PRoom> room_;
    std::shared_ptr<skyway::room::p2p::LocalP2PRoomMember> local_member_;
    std::shared_ptr<listeners::RoomEventListener> room_event_listener_;

    template <class ResponseT, class... Args>
    void SetResponseErrorWithLog(const std::shared_ptr<ResponseT>& response,
                                 const char* format,
                                 Args&&... args) {
        auto error_message = fmt::format(format, std::forward<Args>(args)...);
        RCLCPP_ERROR(this->get_logger(), "%s", error_message.c_str());
        response->success       = false;
        response->error_message = error_message;
    }
};

}  // namespace skyway_ros_bridge

#endif  // SKYWAY_ROS_BRIDGE__SKYWAY_ROS_BRIDGE_HPP_
