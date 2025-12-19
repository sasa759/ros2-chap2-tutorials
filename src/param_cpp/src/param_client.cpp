#include "rclcpp/rclcpp.hpp"
using namespace std::chrono_literals;


class MinamalParamClient:public rclcpp::Node
{
    public:
        MinamalParamClient():Node("Minamal_Param_Client")
        {
            paramClient=std::make_shared<rclcpp::SyncParametersClient>(this,("Minamal_Param_Server"));

        }
        bool connect_server(){
            while(!paramClient->wait_for_service(1s)){
                if(!rclcpp::ok()){
                    return false;
                }
                RCLCPP_INFO(this->get_logger(),"服务器未连接!");
            }
            return true;
        }

        void get_param(){
            RCLCPP_INFO(this->get_logger(),"--------客户端查询参数---------");
            double height=paramClient->get_parameter<double>("height");
            RCLCPP_INFO(this->get_logger(),"height=%.2f",height);
            RCLCPP_INFO(this->get_logger(),"car_type存在吗?:%.d",paramClient->has_parameter("car_type"));
            auto params=paramClient->get_parameters({"car_type","height","wheels"});
            for (auto &param:params)
            {
                RCLCPP_INFO(this->get_logger(),"%s=%s,",param.get_name().c_str(),param.value_to_string().c_str());

            }
        }
        void update_param(){
            RCLCPP_INFO(this->get_logger(),"--------客户端修改参数---------");
            paramClient->set_parameters({rclcpp::Parameter("car_type","Mouse"),
            rclcpp::Parameter("height"),
            //rclcpp::NodeOptions().allow_Undeclared_parameters(true),
            rclcpp::Parameter("width",0.15),
            rclcpp::Parameter("wheels",6)});
        }    
    private:
        rclcpp::SyncParametersClient::SharedPtr paramClient;
  
};
int main(int argc,char const * argv[])
{
    rclcpp::init(argc,argv);
    auto param_client=std::make_shared<MinamalParamClient>();
    bool flag=param_client->connect_server();
    if (!flag){
        return 0;
    }

    param_client->get_param();
    param_client->update_param();
    param_client->get_param();

    rclcpp::shutdown();
    return 0;
}