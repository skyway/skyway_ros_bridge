//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_ROS_BRIDGE__RESOURCE_MANAGER_HPP_
#define SKYWAY_ROS_BRIDGE__RESOURCE_MANAGER_HPP_

#include <rclcpp/publisher_base.hpp>
#include <rclcpp/rclcpp.hpp>
#include <unordered_map>

#include <skyway/media/opencv/opencv_video_renderer.hpp>
#include <skyway/room/interface/room_publication.hpp>
#include <skyway/room/interface/room_subscription.hpp>

#include "listeners/data_stream_forward_listener.hpp"

namespace skyway_ros_bridge {

class BridgeResourceManager {
public:
    void Reset();

    void StorePublishedDataStreamResources(
        const std::string_view publication_id,
        std::shared_ptr<skyway::room::interface::RoomPublication> skyway_publication,
        rclcpp::SubscriptionBase::SharedPtr ros_subscription);

    void StorePublishedVideoStreamResources(
        const std::string publication_id,
        std::shared_ptr<skyway::room::interface::RoomPublication> skyway_publication,
        rclcpp::SubscriptionBase::SharedPtr ros_subscription);

    void StorePublishedRtpVideoStreamResources(
        const std::string publication_id,
        std::shared_ptr<skyway::room::interface::RoomPublication> skyway_publication);

    void StorePublishedDataTopicResources(
        const std::string topic_name,
        std::shared_ptr<skyway::room::interface::RoomSubscription> skyway_subscription,
        rclcpp::PublisherBase::SharedPtr ros_publisher,
        std::shared_ptr<listeners::DataStreamForwardListener> listener);

    void StorePublishedImageTopicResources(
        const std::string topic_name,
        std::shared_ptr<skyway::room::interface::RoomSubscription> skyway_subscription,
        rclcpp::PublisherBase::SharedPtr ros_publisher,
        std::shared_ptr<skyway::media::opencv::OpenCVVideoRenderer> renderer,
        std::shared_ptr<skyway::media::opencv::OpenCVVideoRenderer::Listener> listener);

    bool IsDataTopicBridged(const std::string topic_name) const;

    bool IsImageTopicBridged(const std::string topic_name) const;

    bool IsPublicationExists(const std::string publication_id) const;

    std::string GetSubscriptionIdByTopicName(const std::string topic_name) const;

    void RemovePublishedStreamResources(const std::string publication_id);

    void RemovePublishedTopicResources(const std::string topic_name);

private:
    // Resource for forwarding to SkyWay
    struct PublishedDataStreamInfo {
        std::shared_ptr<skyway::room::interface::RoomPublication> skyway_publication;
        rclcpp::SubscriptionBase::SharedPtr ros_subscription;
    };
    std::unordered_map<std::string, PublishedDataStreamInfo> published_data_streams_;

    struct PublishedVideoStreamInfo {
        std::shared_ptr<skyway::room::interface::RoomPublication> skyway_publication;
        rclcpp::SubscriptionBase::SharedPtr ros_subscription;
    };
    std::unordered_map<std::string, PublishedVideoStreamInfo> published_video_streams_;

    struct PublishedRtpVideoStreamInfo {
        std::shared_ptr<skyway::room::interface::RoomPublication> skyway_publication;
    };
    std::unordered_map<std::string, PublishedRtpVideoStreamInfo> published_rtp_video_streams_;

    // Resource for forwarding to ROS
    struct PublishedDataTopicInfo {
        std::shared_ptr<skyway::room::interface::RoomSubscription> skyway_subscription;
        rclcpp::PublisherBase::SharedPtr ros_publisher;
        std::shared_ptr<listeners::DataStreamForwardListener> listener;
    };
    std::unordered_map<std::string, PublishedDataTopicInfo> published_data_topics_;

    struct PublishedImageTopicInfo {
        std::shared_ptr<skyway::room::interface::RoomSubscription> skyway_subscription;
        rclcpp::PublisherBase::SharedPtr ros_publisher;
        std::shared_ptr<skyway::media::opencv::OpenCVVideoRenderer> renderer;
        std::shared_ptr<skyway::media::opencv::OpenCVVideoRenderer::Listener> listener;
    };
    std::unordered_map<std::string, PublishedImageTopicInfo> published_image_topics_;
};

}  // namespace skyway_ros_bridge

#endif  // SKYWAY_ROS_BRIDGE__RESOURCE_MANAGER_HPP_
