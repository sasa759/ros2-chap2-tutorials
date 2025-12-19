import rclpy 
from rclpy.node import Node
from base_interfaces.msg import Student

class MinamalPublisher(Node):
    def __init__(self):
        super().__init__("stu_Publisher")
        self.publisher_=self.create_publisher(Student,"topic_stu",10)
        timer_period=0.5
        self.timer=self.create_timer(timer_period,self.timer_callerback)
        self.i=0
        
    def timer_callerback(self):
        stu=Student()
        stu.name="zhangsan"
        stu.age=self.i
        stu.height=1.65
        self.publisher_.publish(stu)
        self.get_logger().info("学生信息(py):name=%s,age=%d,height=%.2f"%
        (stu.name,stu.age,stu.height))
        self.i+=1
def main():
    rclpy.init()
    Minamal_Publisher=MinamalPublisher()
    rclpy.spin(Minamal_Publisher)
    rclpy.shutdown()
    


if __name__ == '__main__':
    main()
