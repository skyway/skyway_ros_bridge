//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_ROS_BRIDGE__UTILS_CONVERTER_HPP_
#define SKYWAY_ROS_BRIDGE__UTILS_CONVERTER_HPP_

#include <skyway/model/domain.hpp>
#include <skyway/room/interface/room.hpp>
#include <skyway/room/interface/room_member.hpp>
#include <skyway/room/interface/room_publication.hpp>
#include <skyway/room/interface/room_subscription.hpp>

#include "skyway_ros_bridge_msgs/msg/member.hpp"
#include "skyway_ros_bridge_msgs/msg/publication.hpp"
#include "skyway_ros_bridge_msgs/msg/room.hpp"
#include "skyway_ros_bridge_msgs/msg/subscription.hpp"

namespace skyway_ros_bridge {
namespace utils {

skyway_ros_bridge_msgs::msg::Room ToROSMsg(
    const std::shared_ptr<skyway::room::interface::Room> room);

skyway_ros_bridge_msgs::msg::Member ToROSMsg(
    const std::shared_ptr<skyway::room::interface::RoomMember> member);

skyway_ros_bridge_msgs::msg::Publication ToROSMsg(
    const std::shared_ptr<skyway::room::interface::RoomPublication> publication);

skyway_ros_bridge_msgs::msg::Subscription ToROSMsg(
    const std::shared_ptr<skyway::room::interface::RoomSubscription> subscription);

}  // namespace utils
}  // namespace skyway_ros_bridge

#endif  // SKYWAY_ROS_BRIDGE__UTILS_CONVERTER_HPP_
