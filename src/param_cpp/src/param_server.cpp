#include "rclcpp/rclcpp.hpp"


class MinamalParamServer:public rclcpp::Node
{
    public:
    MinamalParamServer():Node("Minamal_Param_Server",rclcpp::NodeOptions().allow_undeclared_parameters(true))
    {

    }
    void declare_param(){
        this->declare_parameter("car_type","Tiger");
        this->declare_parameter("height",1.50);
        this->declare_parameter("wheels",4);
        //rclccp::NodeOptions().allow_undeclared_parameter(true);
        this->set_parameter(rclcpp::Parameter("undcl_test",100));
    }
    void get_param(){
        RCLCPP_INFO(this->get_logger(),"--------查询参数---------");
        rclcpp::Parameter car_type=this->get_parameter("car_type");
        RCLCPP_INFO(this->get_logger(),"car_type:%s",car_type.as_string().c_str());
        RCLCPP_INFO(this->get_logger(),"height:%.2f",this->get_parameter("height").as_double());
        RCLCPP_INFO(this->get_logger(),"wheels:%.ld",this->get_parameter("wheels").as_int());
        RCLCPP_INFO(this->get_logger(),"包含car_type?:%d",this->has_parameter("car_type"));
        RCLCPP_INFO(this->get_logger(),"包含car_typesXXXXXX?:%d",this->has_parameter("car_typeXXXXXX"));
        auto params=this->get_parameters({"car_type","height","wheels"});
        for (auto &param:params)
        {
            RCLCPP_INFO(this->get_logger(),"name=%s,value=%s",param.get_name().c_str(),param.value_to_string().c_str());

        }
    }
    void update_param(){
        RCLCPP_INFO(this->get_logger(),"--------修改参数---------");
        this->set_parameter(rclcpp::Parameter("height",1.75));
        RCLCPP_INFO(this->get_logger(),"height:%.2f",this->get_parameter("height").as_double());
    }
    void del_param(){
        RCLCPP_INFO(this->get_logger(),"--------删除参数---------");
        //this->underclear_parameter("car_type");
        //RCLCPP_INFO(this->get_logger(),"删除操作后,car_type还存在吗?%d",this->has_parameter("car_type"));

        RCLCPP_INFO(this->get_logger(),"删除操作前,undcl_test还存在吗?%d",this->has_parameter("undcl_test"));
        this->undeclare_parameter("undcl_test");
        RCLCPP_INFO(this->get_logger(),"删除操作前,undcl_test还存在吗?%d",this->has_parameter("undcl_test"));
        

    }
};
int main(int argc,char* argv[])
{
    rclcpp::init(argc,argv);
    auto param_server=std::make_shared<MinamalParamServer>();
    param_server->declare_param();
    param_server->get_param();
    param_server->update_param();
    param_server->del_param();

    rclcpp::spin(param_server);
    rclcpp::shutdown();
    return 0;
}