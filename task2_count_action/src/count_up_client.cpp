#include <chrono>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <memory>
#include <thread>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "task2_count_action/action/count_up.hpp"

class CountUpClient : public rclcpp::Node
{
public:
  using CountUp = task2_count_action::action::CountUp;
  using GoalHandle = rclcpp_action::ClientGoalHandle<CountUp>;

  CountUpClient(int target, int cancel_after)
  : Node("count_up_client"),
    target_(target),
    cancel_after_(cancel_after),
    feedback_count_(0),
    cancel_sent_(false),
    done_(false)
  {
    client_ = rclcpp_action::create_client<CountUp>(this, "count_up");
  }

  bool wait_for_server()
  {
    return client_->wait_for_action_server(std::chrono::seconds(10));
  }

  bool done() const { return done_; }

  void send_goal()
  {
    CountUp::Goal goal;
    goal.target = target_;
    RCLCPP_INFO(this->get_logger(), "发送目标: target=%d", target_);
    if (cancel_after_ > 0) {
      RCLCPP_INFO(this->get_logger(), "进阶模式: 收到第 %d 次反馈后主动取消", cancel_after_);
    }

    auto options = rclcpp_action::Client<CountUp>::SendGoalOptions();
    options.goal_response_callback =
      std::bind(&CountUpClient::goal_response_callback, this, std::placeholders::_1);
    options.feedback_callback =
      std::bind(&CountUpClient::feedback_callback, this, std::placeholders::_1, std::placeholders::_2);
    options.result_callback =
      std::bind(&CountUpClient::result_callback, this, std::placeholders::_1);
    client_->async_send_goal(goal, options);
  }

private:
  void goal_response_callback(const GoalHandle::SharedPtr & goal_handle)
  {
    if (!goal_handle) {
      RCLCPP_WARN(this->get_logger(), "目标被拒绝（target 必须大于 0）");
      done_ = true;
      return;
    }
    RCLCPP_INFO(this->get_logger(), "目标已被接受");
  }

  void feedback_callback(
    GoalHandle::SharedPtr goal_handle,
    const std::shared_ptr<const CountUp::Feedback> feedback)
  {
    ++feedback_count_;
    RCLCPP_INFO(this->get_logger(), "反馈 #%d: current_count = %d",
      feedback_count_, feedback->current_count);
    if (cancel_after_ > 0 && feedback_count_ == cancel_after_ && !cancel_sent_) {
      cancel_sent_ = true;
      RCLCPP_INFO(this->get_logger(), "收到第 %d 次反馈，主动发起取消请求", feedback_count_);
      client_->async_cancel_goal(goal_handle);
    }
  }

  void result_callback(const GoalHandle::WrappedResult & result)
  {
    int final_count = result.result ? result.result->final_count : -1;
    switch (result.code) {
      case rclcpp_action::ResultCode::SUCCEEDED:
        RCLCPP_INFO(this->get_logger(), "最终状态: SUCCEEDED，final_count = %d", final_count);
        break;
      case rclcpp_action::ResultCode::CANCELED:
        RCLCPP_WARN(this->get_logger(), "最终状态: CANCELED，final_count = %d", final_count);
        break;
      case rclcpp_action::ResultCode::ABORTED:
        RCLCPP_ERROR(this->get_logger(), "最终状态: ABORTED");
        break;
      default:
        RCLCPP_ERROR(this->get_logger(), "最终状态: UNKNOWN");
        break;
    }
    done_ = true;
  }

  rclcpp_action::Client<CountUp>::SharedPtr client_;
  int target_;
  int cancel_after_;
  int feedback_count_;
  bool cancel_sent_;
  bool done_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  if (argc < 2) {
    std::cerr << "用法: ros2 run task2_count_action count_up_client <target> [cancel_after]\n";
    rclcpp::shutdown();
    return 1;
  }
  int target = std::atoi(argv[1]);
  int cancel_after = (argc >= 3) ? std::atoi(argv[2]) : 0;
  auto node = std::make_shared<CountUpClient>(target, cancel_after);
  if (!node->wait_for_server()) {
    RCLCPP_ERROR(node->get_logger(), "等待服务端 /count_up 超时");
    rclcpp::shutdown();
    return 1;
  }
  node->send_goal();
  while (rclcpp::ok() && !node->done()) {
    rclcpp::spin_some(node);
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  }
  rclcpp::shutdown();
  return 0;
}
