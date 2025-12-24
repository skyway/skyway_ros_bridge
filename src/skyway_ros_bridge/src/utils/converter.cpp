//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#include "converter.hpp"

#include <skyway/model/domain.hpp>

namespace skyway_ros_bridge {
namespace utils {

skyway_ros_bridge_msgs::msg::Room ToROSMsg(
    const std::shared_ptr<skyway::room::interface::Room> room) {
    skyway_ros_bridge_msgs::msg::Room room_msg;
    room_msg.id       = room->Id();
    room_msg.name     = room->Name().value_or("");
    room_msg.metadata = room->Metadata().value_or("");

    auto members = room->Members();
    room_msg.members.reserve(members.size());
    for (const auto& member : members) {
        room_msg.members.push_back(ToROSMsg(member));
    }

    auto publications = room->Publications();
    room_msg.publications.reserve(publications.size());
    for (const auto& publication : publications) {
        room_msg.publications.push_back(ToROSMsg(publication));
    }

    auto subscriptions = room->Subscriptions();
    room_msg.subscriptions.reserve(subscriptions.size());
    for (const auto& subscription : subscriptions) {
        room_msg.subscriptions.push_back(ToROSMsg(subscription));
    }

    return room_msg;
}

skyway_ros_bridge_msgs::msg::Member ToROSMsg(
    const std::shared_ptr<skyway::room::interface::RoomMember> member) {
    skyway_ros_bridge_msgs::msg::Member member_msg;
    member_msg.id       = member->Id();
    member_msg.name     = member->Name().value_or("");
    member_msg.metadata = member->Metadata().value_or("");
    member_msg.side     = skyway::model::ToString(member->Side());

    auto publications = member->Publications();
    member_msg.publications.reserve(publications.size());
    for (const auto& publication : publications) {
        member_msg.publications.push_back(ToROSMsg(publication));
    }

    auto subscriptions = member->Subscriptions();
    member_msg.subscriptions.reserve(subscriptions.size());
    for (const auto& subscription : subscriptions) {
        member_msg.subscriptions.push_back(ToROSMsg(subscription));
    }

    return member_msg;
}

skyway_ros_bridge_msgs::msg::Publication ToROSMsg(
    const std::shared_ptr<skyway::room::interface::RoomPublication> publication) {
    skyway_ros_bridge_msgs::msg::Publication publication_msg;
    publication_msg.id           = publication->Id();
    publication_msg.metadata     = publication->Metadata().value_or("");
    publication_msg.publisher_id = publication->Publisher()->Id();
    publication_msg.type         = skyway::model::ToString(publication->ContentType());
    return publication_msg;
}

skyway_ros_bridge_msgs::msg::Subscription ToROSMsg(
    const std::shared_ptr<skyway::room::interface::RoomSubscription> subscription) {
    skyway_ros_bridge_msgs::msg::Subscription subscription_msg;
    subscription_msg.id             = subscription->Id();
    subscription_msg.publication_id = subscription->Publication()->Id();
    subscription_msg.subscriber_id  = subscription->Subscriber()->Id();
    return subscription_msg;
}

}  // namespace utils
}  // namespace skyway_ros_bridge
