import rclpy 
from rclpy.node import Node


class MinamalParamServer(Node):
    def __init__(self):
        super().__init__("Minamal_Param_Server",allow_undeclared_parameters=True)
        self.get_logger().info("参数演示")

    def declare_param(self):
        self.declare_parameter("car_type","Tiger")
        self.declare_parameter("height",1.50)
        self.declare_parameter("wheels",4)
        self.p1=rclpy.Parameter("car_type",value="Mouse")
        self.p2=rclpy.Parameter("undel_test",value=100)
        self.set_parameters([self.p1,self.p2])
    
    def get_param(self):
        self.get_logger().info("--------查询参数---------")
        self.get_logger().info("包含car_type吗?:%d"% self.has_parameter("car_type"))
        self.get_logger().info("包含widht吗?:%d"% self.has_parameter("width"))
        params=self.get_parameters(["car_type","height","wheels"])
        self.get_logger().info("解析所有参数:")
        for param in params:
            self.get_logger().info("%s---->%s" % (param.name,param.value))
    
    def update_param(self):
        self.get_logger().info("--------更新参数---------")
        param=self.set_parameters([rclpy.Parameter("car_type",value="horse")])
        param=self.get_parameter("car_type")
        self.get_logger().info("修改后:car_type=%s"% param.value)
    
    def del_param(self):
        self.get_logger().info("--------删除参数---------")
        self.get_logger().info("删除操作前包含car_type吗?%d"%self.has_parameter("car_type"))
        self.undeclare_parameter("car_type")
        self.get_logger().info("删除操作后包含car_type吗?%d"%self.has_parameter("car_type"))
        

        
        


def main():
    rclpy.init()
    server=MinamalParamServer()   
    server.declare_param()
    server.get_param()
    server.update_param()
    server.del_param()
    rclpy.spin(server)
    rclpy.shutdown()
    


if __name__ == '__main__':
    main()