import rclpy 
from rclpy.node import Node
from std_msgs.msg import String

class MinamalSubcriber(Node):
    def __init__(self):
        super().__init__("MinamalSubcriber")
        self.subscription=self.create_subscription(String,"topic",
                                                    self.listener_callback,10)
        self.subscription
        
    def listener_callback(self,msg):

        self.get_logger().info('订阅的消息;"%s"'%msg.data)

def main(args=None):
    rclpy.init(args=args)
    Minamal_Subcriber=MinamalSubcriber()
    rclpy.spin(Minamal_Subcriber)
    rclpy.shutdown()
    


if __name__ == '__main__':
    main()
