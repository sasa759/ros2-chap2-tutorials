import rclpy 
import time
from rclpy.node import Node
from base_interfaces.action import Progress
from rclpy.action import ActionServer
class MinamalActionService(Node):
    def __init__(self):
        super().__init__("Minamal_Action_Service")
        self._action_server_=ActionServer(
            self,
            Progress,
            'get_sum',
            self.execute_callback
        )
        self.get_logger().info("服务器端启动")
    def execute_callback(self,goal_handle):
        self.get_logger().info("开始执行任务......")
        feedback_msg=Progress.Feedback()
        
        sum=0
        for i in range(1,goal_handle.request.num+1):
            sum+=i
            feedback_msg.progress=i/goal_handle.request.num
            self.get_logger().info("连续反馈:%.2f"%feedback_msg.progress)
            goal_handle.publish_feedback(feedback_msg)
            time.sleep(1)
        goal_handle.succeed()
        result=Progress.Result()
        result.sum=sum
        self.get_logger().info("任务完成")
        return result
        
        
 

def main(args=None):
    rclpy.init(args=args)
    action_server=MinamalActionService()
    rclpy.spin(action_server)
    rclpy.shutdown()
    


if __name__ == '__main__':
    main()

