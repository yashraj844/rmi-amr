#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist
import serial
import time


class TurtleToSerial(Node):

    def __init__(self):
        super().__init__('turtle_to_serial')

        # 🔌 Serial connection (CHANGE port if needed)
        self.ser = serial.Serial('/dev/ttyACM0', 9600, timeout=1)
        time.sleep(2)  # wait for Arduino reset

        # 📡 Subscribe to TurtleSim velocity
        self.subscription = self.create_subscription(
            Twist,
            '/turtle1/cmd_vel',
            self.cmd_vel_callback,
            10
        )

        self.get_logger().info('Turtle → Serial bridge started')


    def cmd_vel_callback(self, msg: Twist):

        if msg.linear.x > 0.0:
            command = 'w'
        elif msg.linear.x < 0.0:
            command = 's'
        elif msg.angular.z > 0.0:
            command = 'a'
        elif msg.angular.z < 0.0:
            command = 'd'
        else:
            command = 'k'   # STOP

        self.ser.write(command.encode())
        print("RAW BYTE:", command.encode())
        self.get_logger().info(
            f'Sent: {command} linear {msg.linear.x} , angular {msg.angular.z}'
        )



def main(args=None):
    rclpy.init(args=args)
    node = TurtleToSerial()
    rclpy.spin(node)

    node.ser.close()
    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()
