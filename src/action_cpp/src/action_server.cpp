#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "base_interfaces/action/progress.hpp"

using namespace std::placeholders;
using base_interfaces::action::Progress;
using GoalHandleProgress=rclcpp_action::ServerGoalHandle<Progress>;

class MinamalActionService:public rclcpp::Node
{
    public:
    explicit MinamalActionService(const rclcpp::NodeOptions & options=rclcpp::NodeOptions()):
    Node("Minamal_Action_Service",options)
    {
        this->action_server_=rclcpp_action::create_server<Progress>(this,"get_sum",
            std::bind(&MinamalActionService::handle_goal,this, _1, _2),
            std::bind(&MinamalActionService::handle_cancel,this, _1),
            std::bind(&MinamalActionService::handle_accepted,this, _1));
        RCLCPP_INFO(this->get_logger(),"get_sum动作服务器创建, 等待请求.......");

    }
private:
    rclcpp_action::Server<Progress>::SharedPtr action_server_;
     rclcpp_action::GoalResponse handle_goal(const rclcpp_action::GoalUUID & uuid,
        std::shared_ptr<const Progress::Goal>goal)
        {
            (void)uuid;
            RCLCPP_INFO(this->get_logger(),"接收到动作客户端请求，请求数字为%ld",goal->num);
            if (goal->num<1){
                return rclcpp_action::GoalResponse::REJECT;
            }
            return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
        }
        rclcpp_action::CancelResponse handle_cancel(
            const std::shared_ptr<GoalHandleProgress>goal_handle)
            {
                (void)goal_handle;
                RCLCPP_INFO(this->get_logger(),"接到任务取消任务请求");
                return rclcpp_action::CancelResponse::ACCEPT;
            }
    void execute(const std::shared_ptr<GoalHandleProgress>goal_handle){
        RCLCPP_INFO(this->get_logger(),"开始执行任务...");
        rclcpp::Rate loop_rate(10.0);
        const auto goal=goal_handle->get_goal();
        auto feedback=std::make_shared<Progress::Feedback>();
        auto result=std::make_shared<Progress::Result>();
        int64_t sum=0;
        for (int i=1; (i<=goal->num)&& rclcpp::ok();i++){
            sum+=i;
            if (goal_handle->is_canceling()){
                result->sum=sum;
                goal_handle->canceled(result);
                RCLCPP_INFO(this->get_logger(),"任务取消");
                return;
            }
            feedback->progress=(double_t)i/goal->num;
            goal_handle->publish_feedback(feedback);
            RCLCPP_INFO(this->get_logger(),"连续反馈中，进度:%.2f" ,feedback->progress);
            loop_rate.sleep();
        }
        if (rclcpp::ok()){
            result->sum=sum;
            goal_handle->succeed(result);
            RCLCPP_INFO(this->get_logger(),"任务完成");
        }
    }
    void handle_accepted(const std::shared_ptr<GoalHandleProgress>goal_handle){
        std::thread{std::bind(&MinamalActionService::execute,this,_1),goal_handle}.detach();
    }

};
int main(int argc,char* argv[])
{
    rclcpp::init(argc,argv);
    auto action_server=std::make_shared<MinamalActionService>();
    rclcpp::spin(action_server);
    rclcpp::shutdown();
    return 0;
}