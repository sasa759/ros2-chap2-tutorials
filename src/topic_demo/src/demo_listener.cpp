#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
using namespace std::chrono_literals; 
using std::placeholders::_1;

class MinamalSubcriber:public rclcpp::Node
{
    public:
    MinamalSubcriber():Node("Minamal_Subcriber")
    {
        subscription_=this->create_subscription<std_msgs::msg::String>("topic",10,
        std::bind(&MinamalSubcriber::topic_callback,this,_1));

    }
private:
    void topic_callback(const std_msgs::msg::String& msg) const
    {
        RCLCPP_INFO(this->get_logger(),"订阅的消息;'%s",msg.data.c_str());
    }
    


    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
  
};
int main(int argc,char* argv[])
{
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<MinamalSubcriber>());
    rclcpp::shutdown();
    return 0;
}