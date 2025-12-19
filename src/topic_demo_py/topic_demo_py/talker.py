import rclpy 
from rclpy.node import Node
from std_msgs.msg import String

class MinamalPublisher(Node):
    def __init__(self):
        super().__init__("Minamal_Publisher")
        self.publisher_=self.create_publisher(String,"topic",10)
        timer_period=0.5
        self.timer=self.create_timer(timer_period,self.timer_callerback)
        self.i=0
        
    def timer_callerback(self):
        msg=String()
        msg.data="hello world(py):%d" % self.i
        self.publisher_.publish(msg)
        self.get_logger().info('发布的消息;"%s"'%msg.data)
        self.i+=1
def main():
    rclpy.init()
    Minamal_Publisher=MinamalPublisher()
    rclpy.spin(Minamal_Publisher)
    rclpy.shutdown()
    


if __name__ == '__main__':
    main()
