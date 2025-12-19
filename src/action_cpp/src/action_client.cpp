#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "base_interfaces/action/progress.hpp"

using namespace std::placeholders;
using base_interfaces::action::Progress;
using GoalHandleProgress=rclcpp_action::ClientGoalHandle<Progress>;

class MinamalActionClient:public rclcpp::Node
{
    public:
    explicit MinamalActionClient(const rclcpp::NodeOptions & node_options=rclcpp::NodeOptions())
    :Node("Minamal_Action_Clinet",node_options)
    {
        this->action_client_=rclcpp_action::create_client<Progress>(this,"get_sum");
        //RCLCPP_INFO(this->get_logger(),"get_sum动作服务器创建, 等待请求.......");

    }
    void send_goal(int64_t num)
    {
        if(!this->action_client_){
            RCLCPP_ERROR(this->get_logger(),"动作客户端未被初始化.");
        }
        if(!this->action_client_->wait_for_action_server(std::chrono::seconds(10))){
            RCLCPP_ERROR(this->get_logger(),"服务器端连接失败.");
            return;
        }
        auto goal_msg=Progress::Goal();
        goal_msg.num=num;
        RCLCPP_INFO(this->get_logger(),"发送请求数据.");
        auto send_goal_options=rclcpp_action::Client<Progress>::SendGoalOptions();
        send_goal_options.goal_response_callback=std::bind(&MinamalActionClient::goal_response_callback,this,_1);
        send_goal_options.feedback_callback=std::bind(&MinamalActionClient::feedback_callback,this, _1, _2);
        send_goal_options.result_callback=std::bind(&MinamalActionClient::result_callback,this, _1);
        auto goal_handle_future=this->action_client_->async_send_goal(goal_msg,send_goal_options);
        
    }
private:
    rclcpp_action::Client<Progress>::SharedPtr action_client_;
     void goal_response_callback(GoalHandleProgress::SharedPtr goal_handle){
        if(!goal_handle){
            RCLCPP_ERROR(this->get_logger(),"目标请求被服务器拒绝");
        }else{
            RCLCPP_INFO(this->get_logger(),"目标被接收，等待结果中......");
        }
     }
     
    void feedback_callback(GoalHandleProgress::SharedPtr,const std::shared_ptr 
        <const Progress::Feedback>feedback){
        int32_t progress=(int32_t)(feedback->progress * 100);
        RCLCPP_INFO(this->get_logger(),"当前进度:%d%%",progress);
        }

    void result_callback(const GoalHandleProgress::WrappedResult & result){
        switch(result.code){
            case rclcpp_action::ResultCode::SUCCEEDED:
                break;
            case rclcpp_action::ResultCode::ABORTED:
                RCLCPP_INFO(this->get_logger(),"任务被终止");
            case rclcpp_action::ResultCode::CANCELED:
                RCLCPP_INFO(this->get_logger(),"任务被取消");
                return;
            default:
                RCLCPP_INFO(this->get_logger(),"未知异常");
                return;
        }
         RCLCPP_INFO(this->get_logger(),"未知异常任务执行完毕，最终结果:%ld",result.result->sum);
    }
};
int main(int argc,char* argv[])
{
    rclcpp::init(argc,argv);
    auto action_client=std::make_shared<MinamalActionClient>();
    action_client->send_goal(10);
    rclcpp::spin(action_client);
    rclcpp::shutdown();
    return 0;
}