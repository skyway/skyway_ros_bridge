//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#include "room_event_listener.hpp"

namespace skyway_ros_bridge {
namespace listeners {

RoomEventListener::RoomEventListener(
    rclcpp::Logger logger,
    rclcpp::Publisher<skyway_ros_bridge_msgs::msg::RoomEvent>::SharedPtr publisher)
    : logger_(std::move(logger)), publisher_(std::move(publisher)) {}

void RoomEventListener::OnMetadataUpdated(const std::string& metadata) {
    RCLCPP_INFO(logger_, "Received room metadata updated event.");

    skyway_ros_bridge_msgs::msg::RoomEvent event;
    event.type      = "metadata_updated";
    event.timestamp = rclcpp::Clock(RCL_ROS_TIME).now().nanoseconds();
    event.metadata  = metadata;
    publisher_->publish(event);
}

void RoomEventListener::OnMemberJoined(
    std::shared_ptr<skyway::room::interface::RoomMember> member) {
    RCLCPP_INFO(logger_, "Received member joined event. (member_id: %s)", member->Id().c_str());

    skyway_ros_bridge_msgs::msg::RoomEvent event;
    event.type      = "member_joined";
    event.timestamp = rclcpp::Clock(RCL_ROS_TIME).now().nanoseconds();
    event.member_id = member->Id();
    event.metadata  = member->Metadata().value_or("");
    publisher_->publish(event);
}

void RoomEventListener::OnMemberLeft(std::shared_ptr<skyway::room::interface::RoomMember> member) {
    RCLCPP_INFO(logger_, "Received member left event. (member_id: %s)", member->Id().c_str());

    skyway_ros_bridge_msgs::msg::RoomEvent event;
    event.type      = "member_left";
    event.timestamp = rclcpp::Clock(RCL_ROS_TIME).now().nanoseconds();
    event.member_id = member->Id();
    event.metadata  = member->Metadata().value_or("");
    publisher_->publish(event);
}

void RoomEventListener::OnMemberMetadataUpdated(
    std::shared_ptr<skyway::room::interface::RoomMember> member, const std::string& metadata) {
    RCLCPP_INFO(
        logger_, "Received member metadata updated event. (member_id: %s)", member->Id().c_str());

    skyway_ros_bridge_msgs::msg::RoomEvent event;
    event.type      = "member_metadata_updated";
    event.timestamp = rclcpp::Clock(RCL_ROS_TIME).now().nanoseconds();
    event.member_id = member->Id();
    event.metadata  = metadata;
    publisher_->publish(event);
}

void RoomEventListener::OnStreamPublished(
    std::shared_ptr<skyway::room::interface::RoomPublication> publication) {
    RCLCPP_INFO(logger_,
                "Received stream published event. (publication_id: %s)",
                publication->Id().c_str());

    skyway_ros_bridge_msgs::msg::RoomEvent event;
    event.type             = "stream_published";
    event.timestamp        = rclcpp::Clock(RCL_ROS_TIME).now().nanoseconds();
    event.publication_id   = publication->Id();
    event.publication_type = skyway::model::ToString(publication->ContentType());
    event.metadata         = publication->Metadata().value_or("");
    event.member_id        = publication->Publisher()->Id();
    publisher_->publish(event);
}

void RoomEventListener::OnStreamUnpublished(
    std::shared_ptr<skyway::room::interface::RoomPublication> publication) {
    RCLCPP_INFO(logger_,
                "Received stream unpublished event. (publication_id: %s)",
                publication->Id().c_str());

    skyway_ros_bridge_msgs::msg::RoomEvent event;
    event.type             = "stream_unpublished";
    event.timestamp        = rclcpp::Clock(RCL_ROS_TIME).now().nanoseconds();
    event.publication_id   = publication->Id();
    event.publication_type = skyway::model::ToString(publication->ContentType());
    event.metadata         = publication->Metadata().value_or("");
    event.member_id        = publication->Publisher()->Id();
    publisher_->publish(event);
}

void RoomEventListener::OnPublicationMetadataUpdated(
    std::shared_ptr<skyway::room::interface::RoomPublication> publication,
    const std::string& metadata) {
    RCLCPP_INFO(logger_,
                "Received publication metadata updated event. (publication_id: %s)",
                publication->Id().c_str());

    skyway_ros_bridge_msgs::msg::RoomEvent event;
    event.type             = "publication_metadata_updated";
    event.timestamp        = rclcpp::Clock(RCL_ROS_TIME).now().nanoseconds();
    event.publication_id   = publication->Id();
    event.publication_type = skyway::model::ToString(publication->ContentType());
    event.metadata         = metadata;
    event.member_id        = publication->Publisher()->Id();
    publisher_->publish(event);
}

void RoomEventListener::OnPublicationSubscribed(
    std::shared_ptr<skyway::room::interface::RoomSubscription> subscription) {
    RCLCPP_INFO(logger_,
                "Received publication subscribed event. (publication_id: %s, subscription_id: %s)",
                subscription->Publication()->Id().c_str(),
                subscription->Id().c_str());

    skyway_ros_bridge_msgs::msg::RoomEvent event;
    event.type             = "publication_subscribed";
    event.timestamp        = rclcpp::Clock(RCL_ROS_TIME).now().nanoseconds();
    event.subscription_id  = subscription->Id();
    event.publication_id   = subscription->Publication()->Id();
    event.publication_type = skyway::model::ToString(subscription->Publication()->ContentType());
    event.member_id        = subscription->Subscriber()->Id();
    publisher_->publish(event);
}

void RoomEventListener::OnPublicationUnsubscribed(
    std::shared_ptr<skyway::room::interface::RoomSubscription> subscription) {
    RCLCPP_INFO(
        logger_,
        "Received publication unsubscribed event. (publication_id: %s, subscription_id: %s)",
        subscription->Publication()->Id().c_str(),
        subscription->Id().c_str());

    skyway_ros_bridge_msgs::msg::RoomEvent event;
    event.type             = "publication_unsubscribed";
    event.timestamp        = rclcpp::Clock(RCL_ROS_TIME).now().nanoseconds();
    event.subscription_id  = subscription->Id();
    event.publication_id   = subscription->Publication()->Id();
    event.publication_type = skyway::model::ToString(subscription->Publication()->ContentType());
    event.member_id        = subscription->Subscriber()->Id();
    publisher_->publish(event);
}

}  // namespace listeners
}  // namespace skyway_ros_bridge
