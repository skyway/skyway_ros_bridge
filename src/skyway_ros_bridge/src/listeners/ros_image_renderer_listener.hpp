//
// © NTT DOCOMO BUSINESS, Inc. All Rights Reserved.
//

#ifndef SKYWAY_ROS_BRIDGE__LISTENERS_ROS_IMAGE_RENDERER_LISTENER_HPP_
#define SKYWAY_ROS_BRIDGE__LISTENERS_ROS_IMAGE_RENDERER_LISTENER_HPP_

#include <opencv2/core.hpp>
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>

#include <skyway/media/opencv/opencv_video_renderer.hpp>

namespace skyway_ros_bridge {
namespace listeners {

class ROSImageRendererListener : public skyway::media::opencv::OpenCVVideoRenderer::Listener {
public:
    ROSImageRendererListener(rclcpp::Logger logger,
                             rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher);

    void OnFrame(cv::Mat mat) override;

private:
    rclcpp::Logger logger_;
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_;
};

}  // namespace listeners
}  // namespace skyway_ros_bridge

#endif  // SKYWAY_ROS_BRIDGE__LISTENERS_ROS_IMAGE_RENDERER_LISTENER_HPP_
