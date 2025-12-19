#include "rclcpp/rclcpp.hpp"
#include "base_interfaces/msg/student.hpp"

using namespace std::chrono_literals;
using std::placeholders::_1;
using base_interfaces::msg::Student;
class MinamalSubcriber:public rclcpp::Node
{
    public:
    MinamalSubcriber():Node("student_Subcriber")
    {
        subscription_=this->create_subscription<Student>("topic_stu",10,
        std::bind(&MinamalSubcriber::topic_callback,this,_1));

    }
private:
    void topic_callback(const Student & msg) const
    {
        RCLCPP_INFO(this->get_logger(),"订阅的学生消息:name=%s,age=%d,height=%.2f",
        msg.name.c_str(),msg.age,msg.height);
    }
    


    rclcpp::Subscription<Student>::SharedPtr subscription_;
  
};
int main(int argc,char* argv[])
{
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<MinamalSubcriber>());
    rclcpp::shutdown();
    return 0;
}