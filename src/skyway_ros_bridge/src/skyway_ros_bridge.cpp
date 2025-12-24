//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#include <rclcpp/logging.hpp>
#include <skyway/context.hpp>
#include <skyway/media/codec/h264.hpp>
#include <skyway/media/codec/vp8.hpp>
#include <skyway/media/rtp/rtp_capturer_video_source.hpp>

#include "listeners/data_stream_forward_listener.hpp"
#include "listeners/ros_compressed_image_renderer_listener.hpp"
#include "listeners/ros_image_renderer_listener.hpp"
#include "utils/converter.hpp"

#include "skyway_ros_bridge.hpp"

namespace skyway_ros_bridge {

SkyWayROSBridge::SkyWayROSBridge() : Node("skyway_ros_bridge") {
    RCLCPP_INFO(this->get_logger(),
                "Starting SkyWay ROS Bridge. (LinuxSDK: %s)",
                skyway::Context::GetVersionString().c_str());
    CreateServices();
}

SkyWayROSBridge::~SkyWayROSBridge() {
    RCLCPP_INFO(this->get_logger(), "Shutting down SkyWay ROS Bridge.");

    if (local_member_) {
        local_member_->Leave();
    }
    if (is_context_initialized_) {
        skyway::Context::Dispose();
    }
}

void SkyWayROSBridge::CreateServices() {
    services_.emplace_back(this->create_service<srv::JoinRoom>(
        "join_room",
        [this](const std::shared_ptr<rmw_request_id_t>,
               const std::shared_ptr<srv::JoinRoom::Request> request,
               const std::shared_ptr<srv::JoinRoom::Response> response) {
            this->HandleJoinRoomRequest(request, response);
        }));

    services_.emplace_back(this->create_service<srv::GetCurrentRoom>(
        "get_current_room",
        [this](const std::shared_ptr<rmw_request_id_t>,
               const std::shared_ptr<srv::GetCurrentRoom::Request> request,
               const std::shared_ptr<srv::GetCurrentRoom::Response> response) {
            this->HandleGetCurrentRoomRequest(request, response);
        }));

    services_.emplace_back(this->create_service<srv::LeaveRoom>(
        "leave_room",
        [this](const std::shared_ptr<rmw_request_id_t>,
               const std::shared_ptr<srv::LeaveRoom::Request> request,
               const std::shared_ptr<srv::LeaveRoom::Response> response) {
            this->HandleLeaveRoomRequest(request, response);
        }));

    services_.emplace_back(this->create_service<srv::PublishDataStreamToSkyway>(
        "publish_data_stream_to_skyway",
        [this](const std::shared_ptr<rmw_request_id_t>,
               const std::shared_ptr<srv::PublishDataStreamToSkyway::Request> request,
               const std::shared_ptr<srv::PublishDataStreamToSkyway::Response> response) {
            this->HandlePublishDataStreamToSkywayRequest(request, response);
        }));

    services_.emplace_back(this->create_service<srv::PublishDataTopicFromSkyway>(
        "publish_data_topic_from_skyway",
        [this](const std::shared_ptr<rmw_request_id_t>,
               const std::shared_ptr<srv::PublishDataTopicFromSkyway::Request> request,
               const std::shared_ptr<srv::PublishDataTopicFromSkyway::Response> response) {
            this->HandlePublishDataTopicFromSkywayRequest(request, response);
        }));

    services_.emplace_back(this->create_service<srv::PublishImageTopicFromSkyway>(
        "publish_image_topic_from_skyway",
        [this](const std::shared_ptr<rmw_request_id_t>,
               const std::shared_ptr<srv::PublishImageTopicFromSkyway::Request> request,
               const std::shared_ptr<srv::PublishImageTopicFromSkyway::Response> response) {
            this->HandlePublishImageTopicFromSkywayRequest(request, response);
        }));

    services_.emplace_back(this->create_service<srv::PublishVideoStreamToSkywayByImage>(
        "publish_video_stream_to_skyway_by_image",
        [this](const std::shared_ptr<rmw_request_id_t>,
               const std::shared_ptr<srv::PublishVideoStreamToSkywayByImage::Request> request,
               const std::shared_ptr<srv::PublishVideoStreamToSkywayByImage::Response> response) {
            this->HandlePublishVideoStreamToSkywayByImageRequest(request, response);
        }));

    services_.emplace_back(this->create_service<srv::PublishVideoStreamToSkywayByRtp>(
        "publish_video_stream_to_skyway_by_rtp",
        [this](const std::shared_ptr<rmw_request_id_t>,
               const std::shared_ptr<srv::PublishVideoStreamToSkywayByRtp::Request> request,
               const std::shared_ptr<srv::PublishVideoStreamToSkywayByRtp::Response> response) {
            this->HandlePublishVideoStreamToSkywayByRtpRequest(request, response);
        }));

    services_.emplace_back(this->create_service<srv::UnpublishStream>(
        "unpublish_stream",
        [this](const std::shared_ptr<rmw_request_id_t>,
               const std::shared_ptr<srv::UnpublishStream::Request> request,
               const std::shared_ptr<srv::UnpublishStream::Response> response) {
            this->HandleUnpublishStreamRequest(request, response);
        }));

    services_.emplace_back(this->create_service<srv::UnpublishTopic>(
        "unpublish_topic",
        [this](const std::shared_ptr<rmw_request_id_t>,
               const std::shared_ptr<srv::UnpublishTopic::Request> request,
               const std::shared_ptr<srv::UnpublishTopic::Response> response) {
            this->HandleUnpublishTopicRequest(request, response);
        }));
}

void SkyWayROSBridge::HandleJoinRoomRequest(
    const std::shared_ptr<srv::JoinRoom::Request> request,
    const std::shared_ptr<srv::JoinRoom::Response> response) {
    RCLCPP_DEBUG(this->get_logger(),
                 "Received JoinRoom request. (room_name: %s)",
                 request->room_name.c_str());

    if (request->room_name.empty()) {
        this->SetResponseErrorWithLog(response, "Room name is empty.");
        return;
    }

    // Configure SkyWay context options
    skyway::Context::SkyWayOptions context_options{};
    context_options.audio_backend = skyway::media::AudioBackendType::kNone;
    context_options.log_level     = skyway::global::interface::Logger::kWarn;
    if (request->rtp_input_video_enabled) {
        context_options.rtp.input.video.enabled = true;
        if (request->rtp_input_video_codec == "H264") {
            context_options.rtp.input.video.codec = std::make_shared<skyway::media::codec::H264>();
        } else if (request->rtp_input_video_codec == "VP8") {
            context_options.rtp.input.video.codec = std::make_shared<skyway::media::codec::VP8>();
        } else {
            this->SetResponseErrorWithLog(
                response, "Unsupported RTP input video codec: {}", request->rtp_input_video_codec);
            return;
        }
    }
    is_rtp_input_video_enabled_ = request->rtp_input_video_enabled;

    // Initialize SkyWay
    if (!request->skyway_auth_token.empty()) {
        if (!skyway::Context::Setup(request->skyway_auth_token, nullptr, context_options)) {
            this->SetResponseErrorWithLog(response, "Failed to setup SkyWay context.");
            return;
        }
    } else if (!request->skyway_app_id.empty() && !request->skyway_secret_key.empty()) {
        if (!skyway::Context::SetupForDev(
                request->skyway_app_id, request->skyway_secret_key, nullptr, context_options)) {
            this->SetResponseErrorWithLog(response,
                                          "Failed to setup SkyWay context for development.");
            return;
        }
    } else {
        this->SetResponseErrorWithLog(response, "No SkyWay authentication provided.");
        return;
    }
    is_context_initialized_ = true;

    // Find or create a room
    skyway::room::interface::RoomInitOptions room_options{};
    if (!request->room_name.empty()) {
        room_options.name = request->room_name;
    }
    if (!request->room_metadata.empty()) {
        room_options.metadata = request->room_metadata;
    }
    room_ = skyway::room::p2p::P2PRoom::FindOrCreate(room_options);
    if (!room_) {
        this->SetResponseErrorWithLog(response, "Failed to find or create the room.");
        return;
    }

    // Join the room
    skyway::room::interface::RoomMemberInitOptions member_options{};
    if (!request->member_name.empty()) {
        member_options.name = request->member_name;
    }
    if (!request->member_metadata.empty()) {
        member_options.metadata = request->member_metadata;
    }
    local_member_ = room_->Join(member_options);
    if (!local_member_) {
        this->SetResponseErrorWithLog(response, "Failed to join the room.");
        return;
    }

    // Create room event publisher
    auto room_event_publication = this->create_publisher<skyway_ros_bridge_msgs::msg::RoomEvent>(
        "room_event", rclcpp::QoS(10));

    // Create and add room event listener
    room_event_listener_ =
        std::make_shared<listeners::RoomEventListener>(this->get_logger(), room_event_publication);
    room_->AddEventListener(room_event_listener_.get());

    RCLCPP_INFO(
        this->get_logger(),
        "Successfully joined the room. (room_id=%s, room_name=%s, member_id=%s, member_name=%s)",
        room_->Id().c_str(),
        room_->Name().value_or("").c_str(),
        local_member_->Id().c_str(),
        local_member_->Name().value_or("").c_str());
    response->success = true;
    response->room    = utils::ToROSMsg(room_);
    response->member  = utils::ToROSMsg(local_member_);
}

void SkyWayROSBridge::HandleGetCurrentRoomRequest(
    const std::shared_ptr<srv::GetCurrentRoom::Request>,
    const std::shared_ptr<srv::GetCurrentRoom::Response> response) {
    RCLCPP_DEBUG(this->get_logger(), "Received GetCurrentRoom request.");

    if (!room_ || !local_member_) {
        this->SetResponseErrorWithLog(response, "Not currently in a room.");
        return;
    }

    RCLCPP_INFO(this->get_logger(),
                "Returning current room. (room_name: %s)",
                room_->Name().value_or("").c_str());
    response->success = true;
    response->room    = utils::ToROSMsg(room_);
}

void SkyWayROSBridge::HandleLeaveRoomRequest(
    const std::shared_ptr<srv::LeaveRoom::Request>,
    const std::shared_ptr<srv::LeaveRoom::Response> response) {
    RCLCPP_DEBUG(this->get_logger(), "Received LeaveRoom request.");

    if (!room_ && !local_member_ && !is_context_initialized_) {
        this->SetResponseErrorWithLog(response, "Not currently in a room.");
        return;
    }

    auto is_leave_room_failed = false;
    if (local_member_) {
        auto result = local_member_->Leave();
        if (!result) {
            RCLCPP_WARN(this->get_logger(), "Failed to leave the room.");
            is_leave_room_failed = true;
        } else {
            RCLCPP_INFO(this->get_logger(), "Left the room successfully.");
        }
        local_member_.reset();
    }

    bridge_resource_manager_.Reset();

    room_.reset();
    room_event_listener_.reset();

    if (is_context_initialized_) {
        skyway::Context::Dispose();
        is_context_initialized_ = false;
        RCLCPP_INFO(this->get_logger(), "Disposed SkyWay context.");
    }

    if (is_leave_room_failed) {
        this->SetResponseErrorWithLog(response, "Failed to leave the room.");
        return;
    }

    response->success = true;
}

void SkyWayROSBridge::HandlePublishDataStreamToSkywayRequest(
    const std::shared_ptr<srv::PublishDataStreamToSkyway::Request> request,
    const std::shared_ptr<srv::PublishDataStreamToSkyway::Response> response) {
    RCLCPP_DEBUG(this->get_logger(),
                 "Received PublishDataStreamToSkyway request. (topic_name: %s)",
                 request->topic_name.c_str());

    if (!local_member_) {
        this->SetResponseErrorWithLog(response, "Not currently in a room.");
        return;
    }

    if (request->topic_name.empty()) {
        this->SetResponseErrorWithLog(response, "Topic name is empty.");
        return;
    }

    // Create DataStream
    auto stream = skyway::media::StreamFactory::CreateDataStream();
    if (!stream) {
        this->SetResponseErrorWithLog(response, "Failed to create data stream.");
        return;
    }

    // Create ROS subscription
    auto ros_subscription = create_subscription<std_msgs::msg::String>(
        request->topic_name,
        rclcpp::QoS(10),
        [this, stream](const std_msgs::msg::String::SharedPtr msg) {
            this->ForwardDataMessageToStream(stream, msg);
        });

    // Publish DataStream to SkyWay
    skyway::room::interface::LocalRoomMember::PublicationOptions publication_options{};
    if (!request->metadata.empty()) {
        publication_options.metadata = request->metadata;
    }
    auto publication = local_member_->Publish(stream, publication_options);
    if (!publication) {
        this->SetResponseErrorWithLog(response, "Failed to publish data stream.");
        return;
    }

    bridge_resource_manager_.StorePublishedDataStreamResources(
        publication->Id(), publication, ros_subscription);

    RCLCPP_INFO(this->get_logger(),
                "Successfully published data stream to SkyWay. (topic: %s, publication_id: %s)",
                request->topic_name.c_str(),
                publication->Id().c_str());
    response->success        = true;
    response->publication_id = publication->Id();
}

void SkyWayROSBridge::HandlePublishDataTopicFromSkywayRequest(
    const std::shared_ptr<srv::PublishDataTopicFromSkyway::Request> request,
    const std::shared_ptr<srv::PublishDataTopicFromSkyway::Response> response) {
    RCLCPP_DEBUG(this->get_logger(),
                 "Received PublishDataTopicFromSkyway request. (publication_id: %s, topic: %s)",
                 request->publication_id.c_str(),
                 request->topic_name.c_str());

    if (!local_member_) {
        this->SetResponseErrorWithLog(response, "Not currently in a room.");
        return;
    }

    if (request->topic_name.empty()) {
        this->SetResponseErrorWithLog(response, "Topic name is empty.");
        return;
    }

    if (request->publication_id.empty()) {
        this->SetResponseErrorWithLog(response, "Publication ID is empty.");
        return;
    }

    if (bridge_resource_manager_.IsDataTopicBridged(request->topic_name)) {
        this->SetResponseErrorWithLog(response, "Data topic already exists.");
        return;
    }

    // Check if publication exists
    auto publication = this->GetRoomPublicationById(request->publication_id);
    if (!publication) {
        this->SetResponseErrorWithLog(response, "Publication was not found.");
        return;
    }

    if (publication->ContentType() != skyway::model::ContentType::kData) {
        this->SetResponseErrorWithLog(response, "Publication type is not data.");
        return;
    }

    // Subscribe the publication
    skyway::room::interface::LocalRoomMember::SubscriptionOptions subscription_options{};
    auto subscription = local_member_->Subscribe(publication->Id(), subscription_options);
    if (!subscription) {
        this->SetResponseErrorWithLog(response, "Failed to subscribe the publication.");
        return;
    }

    // Create ROS publisher
    auto ros_publisher =
        create_publisher<std_msgs::msg::String>(request->topic_name, rclcpp::QoS(10));

    // Create listener for incoming data
    auto listener =
        std::make_shared<listeners::DataStreamForwardListener>(this->get_logger(), ros_publisher);

    // Set the listener to remote data stream
    auto remote_stream = std::dynamic_pointer_cast<skyway::core::stream::remote::RemoteDataStream>(
        subscription->Stream());
    if (!remote_stream) {
        this->SetResponseErrorWithLog(response, "Remote data stream is not available.");
        return;
    }
    remote_stream->AddListener(listener.get());

    bridge_resource_manager_.StorePublishedDataTopicResources(
        request->topic_name, subscription, ros_publisher, listener);

    RCLCPP_INFO(this->get_logger(),
                "Successfully published data topic from SkyWay. (topic: %s, publication_id: %s)",
                request->topic_name.c_str(),
                request->publication_id.c_str());
    response->success         = true;
    response->subscription_id = subscription->Id();
}

void SkyWayROSBridge::HandlePublishImageTopicFromSkywayRequest(
    const std::shared_ptr<srv::PublishImageTopicFromSkyway::Request> request,
    const std::shared_ptr<srv::PublishImageTopicFromSkyway::Response> response) {
    RCLCPP_DEBUG(this->get_logger(),
                 "Received PublishImageTopicFromSkyway request. (publication_id: %s, topic: %s)",
                 request->publication_id.c_str(),
                 request->topic_name.c_str());

    if (!local_member_) {
        this->SetResponseErrorWithLog(response, "Not currently in a room.");
        return;
    }

    if (request->topic_name.empty()) {
        this->SetResponseErrorWithLog(response, "Topic name is empty.");
        return;
    }

    if (request->publication_id.empty()) {
        this->SetResponseErrorWithLog(response, "Publication ID is empty.");
        return;
    }

    if (bridge_resource_manager_.IsImageTopicBridged(request->topic_name)) {
        this->SetResponseErrorWithLog(response, "Image topic already exists.");
        return;
    }

    // Check if publication exists
    auto publication = this->GetRoomPublicationById(request->publication_id);
    if (!publication) {
        this->SetResponseErrorWithLog(response, "Publication was not found.");
        return;
    }

    if (publication->ContentType() != skyway::model::ContentType::kVideo) {
        this->SetResponseErrorWithLog(response, "Publication type is not video.");
        return;
    }

    // Subscribe the publication
    skyway::room::interface::LocalRoomMember::SubscriptionOptions subscription_options{};
    auto subscription = local_member_->Subscribe(publication->Id(), subscription_options);
    if (!subscription) {
        this->SetResponseErrorWithLog(response, "Failed to subscribe the publication.");
        return;
    }

    // Create ROS publisher and listener
    rclcpp::PublisherBase::SharedPtr ros_publisher;
    std::shared_ptr<skyway::media::opencv::OpenCVVideoRenderer::Listener> listener;
    rclcpp::SensorDataQoS qos;
    if (request->is_compressed) {
        auto publisher =
            create_publisher<sensor_msgs::msg::CompressedImage>(request->topic_name, qos);
        listener = std::make_shared<listeners::ROSCompressedImageRendererListener>(
            this->get_logger(), publisher);
        ros_publisher = publisher;
    } else {
        auto publisher = create_publisher<sensor_msgs::msg::Image>(request->topic_name, qos);
        listener =
            std::make_shared<listeners::ROSImageRendererListener>(this->get_logger(), publisher);
        ros_publisher = publisher;
    }

    // Set the listener to remote video stream
    auto remote_stream = std::dynamic_pointer_cast<skyway::core::stream::remote::RemoteVideoStream>(
        subscription->Stream());
    if (!remote_stream) {
        this->SetResponseErrorWithLog(response, "Remote video stream is not available.");
        return;
    }

    auto renderer = std::make_shared<skyway::media::opencv::OpenCVVideoRenderer>();
    renderer->RegisterListener(listener.get());
    renderer->Render(remote_stream);

    bridge_resource_manager_.StorePublishedImageTopicResources(
        request->topic_name, subscription, ros_publisher, renderer, listener);

    RCLCPP_INFO(this->get_logger(),
                "Successfully published image topic from SkyWay. (topic: %s, publication_id: %s)",
                request->topic_name.c_str(),
                request->publication_id.c_str());
    response->success         = true;
    response->subscription_id = subscription->Id();
}

void SkyWayROSBridge::HandlePublishVideoStreamToSkywayByImageRequest(
    const std::shared_ptr<srv::PublishVideoStreamToSkywayByImage::Request> request,
    const std::shared_ptr<srv::PublishVideoStreamToSkywayByImage::Response> response) {
    RCLCPP_DEBUG(this->get_logger(),
                 "Received PublishVideoStreamToSkywayByImage request. (topic_name: %s)",
                 request->topic_name.c_str());

    if (!local_member_) {
        this->SetResponseErrorWithLog(response, "Not currently in a room.");
        return;
    }

    if (is_rtp_input_video_enabled_) {
        this->SetResponseErrorWithLog(
            response, "Cannot publish video stream by image when RTP input video is enabled.");
        return;
    }

    if (request->topic_name.empty()) {
        this->SetResponseErrorWithLog(response, "Topic name is empty.");
        return;
    }

    // Create VideoStream with OpenCV capturer
    auto capturer = std::make_shared<skyway::media::opencv::OpenCVCapturerVideoSource>();
    auto stream   = skyway::media::StreamFactory::CreateVideoStream(capturer);
    if (!stream) {
        this->SetResponseErrorWithLog(response, "Failed to create video stream.");
        return;
    }

    // Create ROS subscription
    rclcpp::SensorDataQoS qos;
    rclcpp::SubscriptionBase::SharedPtr ros_subscription;
    if (request->is_compressed) {
        ros_subscription = create_subscription<sensor_msgs::msg::CompressedImage>(
            request->topic_name,
            qos,
            [this, capturer](const sensor_msgs::msg::CompressedImage::SharedPtr msg) {
                this->ForwardCompressedImageMessageToCapturer(capturer, msg);
            });
    } else {
        ros_subscription = create_subscription<sensor_msgs::msg::Image>(
            request->topic_name,
            qos,
            [this, capturer](const sensor_msgs::msg::Image::SharedPtr msg) {
                this->ForwardImageMessageToCapturer(capturer, msg);
            });
    }

    // Publish VideoStream to SkyWay
    skyway::room::interface::LocalRoomMember::PublicationOptions publication_options{};
    if (!request->metadata.empty()) {
        publication_options.metadata = request->metadata;
    }
    auto publication = local_member_->Publish(stream, publication_options);
    if (!publication) {
        this->SetResponseErrorWithLog(response, "Failed to publish video stream.");
        return;
    }

    bridge_resource_manager_.StorePublishedVideoStreamResources(
        publication->Id(), publication, ros_subscription);

    RCLCPP_INFO(this->get_logger(),
                "Successfully published video stream to SkyWay. (topic: %s, publication_id: %s)",
                request->topic_name.c_str(),
                publication->Id().c_str());
    response->success        = true;
    response->publication_id = publication->Id();
}

void SkyWayROSBridge::HandlePublishVideoStreamToSkywayByRtpRequest(
    const std::shared_ptr<srv::PublishVideoStreamToSkywayByRtp::Request> request,
    const std::shared_ptr<srv::PublishVideoStreamToSkywayByRtp::Response> response) {
    RCLCPP_DEBUG(this->get_logger(),
                 "Received PublishVideoStreamToSkywayByRtp request. (ip: %s, port: %u)",
                 request->recv_rtp_ipv4.c_str(),
                 request->recv_rtp_port);

    if (!local_member_) {
        this->SetResponseErrorWithLog(response, "Not currently in a room.");
        return;
    }

    if (!is_rtp_input_video_enabled_) {
        this->SetResponseErrorWithLog(response, "RTP input video is not enabled.");
        return;
    }

    if (request->recv_rtp_ipv4.empty() || request->recv_rtp_port == 0) {
        this->SetResponseErrorWithLog(response, "RTP IPv4 or port is invalid.");
        return;
    }

    // Create RTP video source
    skyway::media::rtp::interface::RtpCapturerVideoSourceOptions options{};
    options.recv_rtp_ipv4 = request->recv_rtp_ipv4;
    options.recv_rtp_port = request->recv_rtp_port;
    if (!request->send_rtcp_ipv4.empty() && request->send_rtcp_port != 0) {
        options.send_rtcp_ipv4 = request->send_rtcp_ipv4;
        options.send_rtcp_port = request->send_rtcp_port;
    }
    auto rtp_source = skyway::media::rtp::RtpCapturerVideoSource::Create(options);
    if (!rtp_source) {
        this->SetResponseErrorWithLog(response, "Failed to create RTP video source.");
        return;
    }

    // Start receiving RTP packets
    auto is_receiving = rtp_source->StartReceiving();
    if (!is_receiving) {
        this->SetResponseErrorWithLog(response, "Failed to start receiving RTP packets.");
        return;
    }

    auto stream = skyway::media::StreamFactory::CreateVideoStream(rtp_source);
    if (!stream) {
        this->SetResponseErrorWithLog(response, "Failed to create video stream.");
        return;
    }

    // Publish VideoStream to SkyWay
    skyway::room::interface::LocalRoomMember::PublicationOptions publication_options{};
    if (!request->metadata.empty()) {
        publication_options.metadata = request->metadata;
    }
    auto publication = local_member_->Publish(stream, publication_options);
    if (!publication) {
        this->SetResponseErrorWithLog(response, "Failed to publish video stream.");
        return;
    }

    bridge_resource_manager_.StorePublishedRtpVideoStreamResources(publication->Id(), publication);

    RCLCPP_INFO(
        get_logger(),
        "Successfully published RTP video stream to SkyWay. (ip: %s, port: %u, publication_id: %s)",
        request->recv_rtp_ipv4.c_str(),
        request->recv_rtp_port,
        publication->Id().c_str());
    response->success        = true;
    response->publication_id = publication->Id();
}

void SkyWayROSBridge::HandleUnpublishStreamRequest(
    const std::shared_ptr<srv::UnpublishStream::Request> request,
    const std::shared_ptr<srv::UnpublishStream::Response> response) {
    RCLCPP_DEBUG(this->get_logger(),
                 "Received UnpublishStream request. (publication_id: %s)",
                 request->publication_id.c_str());

    if (!bridge_resource_manager_.IsPublicationExists(request->publication_id)) {
        this->SetResponseErrorWithLog(response, "Publication not found.");
        return;
    }
    local_member_->Unpublish(request->publication_id);
    bridge_resource_manager_.RemovePublishedStreamResources(request->publication_id);

    RCLCPP_INFO(this->get_logger(),
                "Successfully unpublished stream. (publication_id: %s)",
                request->publication_id.c_str());
    response->success = true;
}

void SkyWayROSBridge::HandleUnpublishTopicRequest(
    const std::shared_ptr<srv::UnpublishTopic::Request> request,
    const std::shared_ptr<srv::UnpublishTopic::Response> response) {
    RCLCPP_DEBUG(this->get_logger(),
                 "Received UnpublishTopic request. (topic_name: %s)",
                 request->topic_name.c_str());

    auto subscriptionId =
        bridge_resource_manager_.GetSubscriptionIdByTopicName(request->topic_name);
    if (subscriptionId.empty()) {
        this->SetResponseErrorWithLog(response, "The topic was not bridged.");
        return;
    }

    local_member_->Unsubscribe(subscriptionId);
    bridge_resource_manager_.RemovePublishedTopicResources(request->topic_name);

    RCLCPP_INFO(this->get_logger(),
                "Successfully unpublished topic. (topic_name: %s)",
                request->topic_name.c_str());
    response->success = true;
}

void SkyWayROSBridge::ForwardDataMessageToStream(
    std::shared_ptr<skyway::core::stream::local::LocalDataStream> stream,
    const std_msgs::msg::String::SharedPtr msg) {
    if (!msg) {
        RCLCPP_WARN(this->get_logger(), "Received null data message.");
        return;
    }

    if (!stream->Write(msg->data)) {
        RCLCPP_WARN(this->get_logger(), "Failed to write data stream message.");
    }
}

void SkyWayROSBridge::ForwardImageMessageToCapturer(
    std::shared_ptr<skyway::media::opencv::OpenCVCapturerVideoSource> capturer,
    const sensor_msgs::msg::Image::SharedPtr msg) {
    if (!msg) {
        RCLCPP_WARN(this->get_logger(), "Received null image message.");
        return;
    }

    cv::Mat frame(
        msg->height, msg->width, CV_8UC3, const_cast<uint8_t*>(msg->data.data()), msg->step);

    if (frame.empty()) {
        RCLCPP_WARN(this->get_logger(), "Received empty image message.");
        return;
    }

    capturer->Render(frame);
}

void SkyWayROSBridge::ForwardCompressedImageMessageToCapturer(
    std::shared_ptr<skyway::media::opencv::OpenCVCapturerVideoSource> capturer,
    const sensor_msgs::msg::CompressedImage::SharedPtr msg) {
    if (!msg) {
        RCLCPP_WARN(this->get_logger(), "Received null compressed image message.");
        return;
    }

    std::vector<uchar> buffer(msg->data.begin(), msg->data.end());
    cv::Mat frame = cv::imdecode(buffer, cv::IMREAD_COLOR);
    if (frame.empty()) {
        RCLCPP_WARN(this->get_logger(), "Failed to decode compressed image message.");
        return;
    }

    capturer->Render(frame);
}

std::shared_ptr<skyway::room::interface::RoomPublication> SkyWayROSBridge::GetRoomPublicationById(
    const std::string publication_id) const {
    for (const auto& publication : room_->Publications()) {
        if (publication && publication->Id() == publication_id) {
            return publication;
        }
    }
    return nullptr;
}

}  // namespace skyway_ros_bridge
