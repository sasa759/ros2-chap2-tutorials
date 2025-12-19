import rclpy 
from rclpy.node import Node
from base_interfaces.srv import AddInts

class MinamalService(Node):
    def __init__(self):
        super().__init__("MinamalService")
        self.srv=self.create_service(AddInts,"add_ints",
                                                    self.add_two_ints_callback)
        self.get_logger().info("服务器端启动")
        
    def add_two_ints_callback(self,request,response):
        response.sum=request.num1+request.num2

        self.get_logger().info('请求数据:(%d,%d),响应结果(%d)'%(request.num1,request.num2,response.sum))
        return response

def main(args=None):
    rclpy.init(args=args)
    Minamal_Service=MinamalService()
    rclpy.spin(Minamal_Service)
    rclpy.shutdown()
    


if __name__ == '__main__':
    main()