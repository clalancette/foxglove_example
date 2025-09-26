#include <chrono>
#include <cstdio>
#include <memory>
#include <utility>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_components/register_node_macro.hpp"

#include "example_msgs/msg/example.hpp"

using namespace std::chrono_literals;

namespace example_talker
{
// Create a Talker class that subclasses the generic rclcpp::Node base class.
// The main function below will instantiate the class as a ROS node.
class ExampleTalker final : public rclcpp::Node
{
public:
  explicit ExampleTalker(const rclcpp::NodeOptions & options)
  : Node("example_talker", options)
  {
    // Create a function for when messages are to be sent.
    auto publish_message =
      [this]() -> void
      {
        msg_ = std::make_unique<example_msgs::msg::Example>();
        msg_->event_type = 5;
        msg_->stamp = this->now();
        msg_->sequence_number = count_++;
        RCLCPP_INFO(this->get_logger(), "Publishing");
        // Put the message into a queue to be processed by the middleware.
        // This call is non-blocking.
        pub_->publish(std::move(msg_));
      };
    // Create a publisher with a custom Quality of Service profile.
    // Uniform initialization is suggested so it can be trivially changed to
    // rclcpp::KeepAll{} if the user wishes.
    // (rclcpp::KeepLast(7) -> rclcpp::KeepAll() fails to compile)
    rclcpp::QoS qos(rclcpp::KeepLast{7});
    pub_ = this->create_publisher<example_msgs::msg::Example>("chatter_example", qos);

    // Use a timer to schedule periodic message publishing.
    timer_ = this->create_wall_timer(1s, publish_message);
  }

private:
  int64_t count_ = 1;
  std::unique_ptr<example_msgs::msg::Example> msg_;
  rclcpp::Publisher<example_msgs::msg::Example>::SharedPtr pub_;
  rclcpp::TimerBase::SharedPtr timer_;
};

}  // namespace example_talker

RCLCPP_COMPONENTS_REGISTER_NODE(example_talker::ExampleTalker)
