//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_ROS_BRIDGE__LISTENERS_ROOM_EVENT_LISTENER_HPP_
#define SKYWAY_ROS_BRIDGE__LISTENERS_ROOM_EVENT_LISTENER_HPP_

#include <rclcpp/rclcpp.hpp>

#include <skyway/room/interface/room.hpp>

#include <skyway_ros_bridge_msgs/msg/room_event.hpp>

namespace skyway_ros_bridge {
namespace listeners {

class RoomEventListener : public skyway::room::interface::Room::EventListener {
public:
    RoomEventListener(
        rclcpp::Logger logger,
        rclcpp::Publisher<skyway_ros_bridge_msgs::msg::RoomEvent>::SharedPtr publisher);

    void OnMetadataUpdated(const std::string& metadata) override;

    void OnMemberJoined(std::shared_ptr<skyway::room::interface::RoomMember> member) override;
    void OnMemberLeft(std::shared_ptr<skyway::room::interface::RoomMember> member) override;
    void OnMemberMetadataUpdated(std::shared_ptr<skyway::room::interface::RoomMember> member,
                                 const std::string& metadata) override;

    void OnStreamPublished(
        std::shared_ptr<skyway::room::interface::RoomPublication> publication) override;
    void OnStreamUnpublished(
        std::shared_ptr<skyway::room::interface::RoomPublication> publication) override;
    void OnPublicationMetadataUpdated(
        std::shared_ptr<skyway::room::interface::RoomPublication> publication,
        const std::string& metadata) override;

    void OnPublicationSubscribed(
        std::shared_ptr<skyway::room::interface::RoomSubscription> subscription) override;
    void OnPublicationUnsubscribed(
        std::shared_ptr<skyway::room::interface::RoomSubscription> subscription) override;

private:
    rclcpp::Logger logger_;
    rclcpp::Publisher<skyway_ros_bridge_msgs::msg::RoomEvent>::SharedPtr publisher_;
};

}  // namespace listeners
}  // namespace skyway_ros_bridge

#endif  // SKYWAY_ROS_BRIDGE__LISTENERS_ROOM_EVENT_LISTENER_HPP_
