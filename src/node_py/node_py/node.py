import rclpy

def main():
    rclpy.init()
    node=rclpy.create_node("hellowoeld_node")
    node.get_logger().info("helloworld")
    rclpy.shutdown()
    

if __name__ == '__main__':
    main()
