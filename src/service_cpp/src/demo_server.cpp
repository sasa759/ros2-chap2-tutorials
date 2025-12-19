#include "rclcpp/rclcpp.hpp"
#include "base_interfaces/srv/add_ints.hpp"

using base_interfaces::srv::AddInts;
using std::placeholders::_1;
using std::placeholders::_2;
class MinamalService:public rclcpp::Node
{
    public:
    MinamalService():Node("Minamal_Service")
    {
        server=this->create_service<AddInts>("add_ints",std::bind(&MinamalService::add,this,_1,_2));
        RCLCPP_INFO(this->get_logger(),"add_ins服务器端启动完毕,等待请求提交.....");

    }
private:
    void add(const AddInts::Request::SharedPtr req,const AddInts::Response::SharedPtr res){
        res->sum=req->num1+req->num2;
        RCLCPP_INFO(this->get_logger(),"请求数据:(%d,%d),响应结果:%d",req->num1,req->num2,res->sum);

    }


    rclcpp::Service<AddInts>::SharedPtr server;
    size_t count_;
};
int main(int argc,char* argv[])
{
    rclcpp::init(argc,argv);
    auto server=std::make_shared<MinamalService>();
    rclcpp::spin(server);
    rclcpp::shutdown();
    return 0;
}