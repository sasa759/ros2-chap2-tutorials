import rclpy 
from rclpy.node import Node
from rcl_interfaces.srv import ListParameters
from rcl_interfaces.srv import GetParameters
from rcl_interfaces.srv import SetParameters
from rcl_interfaces.msg import ParameterType
from rcl_interfaces.msg import Parameter
from rcl_interfaces.msg import ParameterValue
from ros2param.api import get_parameter_value

class MinamalParamClient(Node):
    def __init__(self):
        super().__init__("Minamal_Param_Client")

    def list_params(self):
        cli_list=self.create_client(ListParameters,'/Minamal_Param_Server/list_parameters')
        while not cli_list.wait_for_service(timeout_sec=1.0):
            self.get_logger().info("列出参数服务连接中，请稍后.......")
        req=ListParameters.Request()
        future=cli_list.call_async(req)
        rclpy.spin_until_future_complete(self,future)
        return future.result()
    
    def get_params(self,names):
        cli_get=self.create_client(GetParameters,'/Minamal_Param_Server/get_parameters')
        while not cli_get.wait_for_service(timeout_sec=1.0):
            self.get_logger().info("列出参数服务连接中，请稍后.......")
        req=GetParameters.Request()
        future=cli_get.call_async(req)
        rclpy.spin_until_future_complete(self,future)
        return future.result()
    
    def set_params(self):
        cli_set=self.create_client(SetParameters,'/Minamal_Param_Server/set_parameters')
        while not cli_set.wait_for_service(timeout_sec=1.0):
            self.get_logger().info("列出参数服务连接中，请稍后.......")
        req=SetParameters.Request()
        future=cli_set.call_async(req)
        p1=Parameter()
        p1.name="car_type"
        p1.value=get_parameter_value(string_value="Pig")
        
        p2=Parameter()
        p2.name="height"
        v2=ParameterValue()
        v2.type=ParameterType.PARAMETER_DOUBLE
        v2.double_value=0.3
        p2.value=v2
        #p2.value=get_parameter_value(string_value="0.3")
        req._parameters=[p1,p2]
        future=cli_set.call_async(req)
        rclpy.spin_until_future_complete(self,future)
        return future.result()    
       

def main():
    rclpy.init()
    param_client=MinamalParamClient()   
    param_client.get_logger().info("-----获取参数列表------")
    response=param_client.list_params()
    for name in response.result.names:
        param_client.get_logger().info(name)
    param_client.get_logger().info("-----获取参数------")
    names=["height","car_type"]
    response=param_client.get_params(names)
    for v in response.values:
        if v.type==ParameterType.PARAMETER_STRING:
            param_client.get_logger().info("字符串值:%s"%v.string_value)
        elif v.type==ParameterType.PARAMETER_DOUBLE:
            param_client.get_logger().info("浮点值:%.2f"%v.double_value)
    param_client.get_logger().info("-----设置参数------")
    response=param_client.set_params()
    results=response.results
    param_client.get_logger().info("设置了%d个参数"%len(results))
    for result in results:
        if not result.successful:
           param_client.get_logger().info("参数设置失败") 
    rclpy.shutdown()
    


if __name__ == '__main__':
    main()