#include <functional>
#include <memory>
#include <thread>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "task2_count_action/action/count_up.hpp"

class CountUpServer : public rclcpp::Node
{
public:
  using CountUp = task2_count_action::action::CountUp;
  using GoalHandleCountUp = rclcpp_action::ServerGoalHandle<CountUp>;

  CountUpServer()
  : Node("count_up_server")
  {
    using namespace std::placeholders;
    action_server_ = rclcpp_action::create_server<CountUp>(
      this,
      "count_up",
      std::bind(&CountUpServer::handle_goal, this, _1, _2),
      std::bind(&CountUpServer::handle_cancel, this, _1),
      std::bind(&CountUpServer::handle_accepted, this, _1));
    RCLCPP_INFO(this->get_logger(), "Action 服务端已启动，Action 名: /count_up");
  }

private:
  rclcpp_action::Server<CountUp>::SharedPtr action_server_;

  rclcpp_action::GoalResponse handle_goal(
    const rclcpp_action::GoalUUID & uuid,
    std::shared_ptr<const CountUp::Goal> goal)
  {
    (void)uuid;
    if (goal->target <= 0) {
      RCLCPP_WARN(this->get_logger(), "拒绝目标 %d：目标必须大于 0", goal->target);
      return rclcpp_action::GoalResponse::REJECT;
    }
    RCLCPP_INFO(this->get_logger(), "接受目标 %d", goal->target);
    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
  }

  rclcpp_action::CancelResponse handle_cancel(
    const std::shared_ptr<GoalHandleCountUp> goal_handle)
  {
    (void)goal_handle;
    RCLCPP_INFO(this->get_logger(), "收到取消请求");
    return rclcpp_action::CancelResponse::ACCEPT;
  }

  void handle_accepted(const std::shared_ptr<GoalHandleCountUp> goal_handle)
  {
    using namespace std::placeholders;
    std::thread{std::bind(&CountUpServer::execute, this, _1), goal_handle}.detach();
  }

  void execute(const std::shared_ptr<GoalHandleCountUp> goal_handle)
  {
    const int target = goal_handle->get_goal()->target;
    RCLCPP_INFO(this->get_logger(), "开始执行目标 %d", target);
    auto feedback = std::make_shared<CountUp::Feedback>();
    auto result = std::make_shared<CountUp::Result>();
    int current = 0;
    rclcpp::Rate loop_rate(1);

    while (current < target) {
      if (!rclcpp::ok()) return;
      if (goal_handle->is_canceling()) {
        result->final_count = current;
        goal_handle->canceled(result);
        RCLCPP_INFO(this->get_logger(), "目标已被取消，实际计数 %d", current);
        return;
      }
      ++current;
      feedback->current_count = current;
      goal_handle->publish_feedback(feedback);
      RCLCPP_INFO(this->get_logger(), "反馈当前计数: %d", current);
      if (current >= target) break;
      loop_rate.sleep();
    }

    result->final_count = current;
    goal_handle->succeed(result);
    RCLCPP_INFO(this->get_logger(), "目标完成，最终计数 %d", current);
  }
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<CountUpServer>());
  rclcpp::shutdown();
  return 0;
}
