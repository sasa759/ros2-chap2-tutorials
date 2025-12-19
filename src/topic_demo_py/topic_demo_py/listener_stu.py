import rclpy 
from rclpy.node import Node
from base_interfaces.msg import Student

class MinamalSubcriber(Node):
    def __init__(self):
        super().__init__("MinamalSubcriber")
        self.subscription=self.create_subscription(Student,"topic_stu",
                                                    self.listener_callback,10)
        self.subscription
        
    def listener_callback(self,msg):

        self.get_logger().info('订阅的消息:name=%s,age=%d,height=%.2f'%
        (msg.name,msg.age,msg.height))

def main(args=None):
    rclpy.init(args=args)
    Minamal_Subcriber=MinamalSubcriber()
    rclpy.spin(Minamal_Subcriber)
    rclpy.shutdown()
    


if __name__ == '__main__':
    main()
