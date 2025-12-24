//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#include "bridge_resource_manager.hpp"

namespace skyway_ros_bridge {

void BridgeResourceManager::Reset() {
    published_data_streams_.clear();
    published_data_topics_.clear();
    published_video_streams_.clear();
    published_image_topics_.clear();
    published_rtp_video_streams_.clear();
}

void BridgeResourceManager::StorePublishedDataStreamResources(
    const std::string_view publication_id,
    std::shared_ptr<skyway::room::interface::RoomPublication> skyway_publication,
    rclcpp::SubscriptionBase::SharedPtr ros_subscription) {
    published_data_streams_.emplace(std::string(publication_id),
                                    PublishedDataStreamInfo{skyway_publication, ros_subscription});
}

void BridgeResourceManager::StorePublishedVideoStreamResources(
    const std::string publication_id,
    std::shared_ptr<skyway::room::interface::RoomPublication> skyway_publication,
    rclcpp::SubscriptionBase::SharedPtr ros_subscription) {
    published_video_streams_.emplace(
        publication_id, PublishedVideoStreamInfo{skyway_publication, ros_subscription});
}

void BridgeResourceManager::StorePublishedRtpVideoStreamResources(
    const std::string publication_id,
    std::shared_ptr<skyway::room::interface::RoomPublication> skyway_publication) {
    published_rtp_video_streams_.emplace(publication_id,
                                         PublishedRtpVideoStreamInfo{skyway_publication});
}

void BridgeResourceManager::StorePublishedDataTopicResources(
    const std::string topic_name,
    std::shared_ptr<skyway::room::interface::RoomSubscription> skyway_subscription,
    rclcpp::PublisherBase::SharedPtr ros_publisher,
    std::shared_ptr<listeners::DataStreamForwardListener> listener) {
    published_data_topics_.emplace(
        topic_name, PublishedDataTopicInfo{skyway_subscription, ros_publisher, listener});
}

void BridgeResourceManager::StorePublishedImageTopicResources(
    const std::string topic_name,
    std::shared_ptr<skyway::room::interface::RoomSubscription> skyway_subscription,
    rclcpp::PublisherBase::SharedPtr ros_publisher,
    std::shared_ptr<skyway::media::opencv::OpenCVVideoRenderer> renderer,
    std::shared_ptr<skyway::media::opencv::OpenCVVideoRenderer::Listener> listener) {
    published_image_topics_.emplace(
        topic_name,
        PublishedImageTopicInfo{skyway_subscription, ros_publisher, renderer, listener});
}

bool BridgeResourceManager::IsDataTopicBridged(const std::string topic_name) const {
    return published_data_topics_.find(topic_name) != published_data_topics_.end();
}

bool BridgeResourceManager::IsImageTopicBridged(const std::string topic_name) const {
    return published_image_topics_.find(topic_name) != published_image_topics_.end();
}

bool BridgeResourceManager::IsPublicationExists(const std::string publication_id) const {
    if (published_data_streams_.find(publication_id) != published_data_streams_.end()) {
        return true;
    }
    if (published_video_streams_.find(publication_id) != published_video_streams_.end()) {
        return true;
    }
    if (published_rtp_video_streams_.find(publication_id) != published_rtp_video_streams_.end()) {
        return true;
    }
    return false;
}

std::string BridgeResourceManager::GetSubscriptionIdByTopicName(
    const std::string topic_name) const {
    auto data_topic_it = published_data_topics_.find(topic_name);
    if (data_topic_it != published_data_topics_.end()) {
        return data_topic_it->second.skyway_subscription->Id();
    }

    auto image_topic_it = published_image_topics_.find(topic_name);
    if (image_topic_it != published_image_topics_.end()) {
        return image_topic_it->second.skyway_subscription->Id();
    }

    return "";
}

void BridgeResourceManager::RemovePublishedStreamResources(const std::string publication_id) {
    published_data_streams_.erase(publication_id);
    published_video_streams_.erase(publication_id);
    published_rtp_video_streams_.erase(publication_id);
}

void BridgeResourceManager::RemovePublishedTopicResources(const std::string topic_name) {
    published_data_topics_.erase(topic_name);
    published_image_topics_.erase(topic_name);
}

}  // namespace skyway_ros_bridge
