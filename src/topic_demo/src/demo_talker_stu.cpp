#include "rclcpp/rclcpp.hpp"
#include "base_interfaces/msg/student.hpp"

using namespace std::chrono_literals;
using base_interfaces::msg::Student;

class MinamalPublisher:public rclcpp::Node
{
    public:
    MinamalPublisher():Node("student_Publisher"),count_(0)
    {
        publisher_=this->create_publisher<Student>("topic_stu",10);
        timer_=this->create_wall_timer(500ms,std::bind(&MinamalPublisher::timer_callback,this));

    }
private:
    void timer_callback()
    {
        auto stu=Student();
        stu.name="zhangsan";
        stu.age=count_++;
        stu.height=1.65;
        RCLCPP_INFO(this->get_logger(),"学生信息;name=%s,age=%d,height=%.2f",
        stu.name.c_str(),stu.age,stu.height);
        publisher_->publish(stu);

    }
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<Student>::SharedPtr publisher_;
    size_t count_;
};
int main(int argc,char* argv[])
{
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<MinamalPublisher>());
    rclcpp::shutdown();
    return 0;
}