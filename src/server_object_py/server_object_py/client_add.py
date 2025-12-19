import sys
import rclpy 
from rclpy.node import Node
from base_interfaces.srv import AddInts

class MinamalClinet(Node):
    def __init__(self):
        super().__init__("MinamalClinet")
        self.client=self.create_client(AddInts,"add_ints")
        self.get_logger().info("服务器端启动")
        while not self.client.wait_for_service(timeout_sec=1.0):
            self.get_logger().info('服务器连接中......')
        self.req=AddInts.Request()
    def send_request(self):
        self.req.num1=int(sys.argv[1])
        self.req.num2=int(sys.argv[2])
        self.future=self.client.call_async(self.req)

def main(args=None):
    rclpy.init(args=args)
    Minamal_Client=MinamalClinet()
    Minamal_Client.send_request()
    
    rclpy.spin_until_future_complete(Minamal_Client,Minamal_Client.future)
    try:
        response=Minamal_Client.future.result()
    except Exception as e:
        Minamal_Client.get_logger().info('服务请求失败:%r'%(e,))
    else:
        Minamal_Client.get_logger().info('响应结果:%d+%d=%d'%(Minamal_Client.req.num1,Minamal_Client.req.num2,response.sum))
    rclpy.shutdown()
    


if __name__ == '__main__':
    main()