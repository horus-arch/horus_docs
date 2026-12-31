#!/usr/bin/env python3
"""
Stand for a box that gives a pulse to a camera or a force plate.

A real one switches a pin. HORUS asks for the pulse with a service, and records when it was.
"""

import rclpy
from sensor_msgs.msg import TimeReference
from std_srvs.srv import Trigger


def main():
    """Give a pulse whenever somebody asks."""
    rclpy.init()
    node = rclpy.create_node('pulse_box', namespace='sensors')
    times = node.create_publisher(TimeReference, '~/trigger', 10)

    def pulse(request, response):
        now = node.get_clock().now()  # here: switch the pin on, and off after some milliseconds
        when = TimeReference(source='pulse_box')
        when.header.stamp = now.to_msg()
        times.publish(when)
        response.success = True
        return response

    node.create_service(Trigger, '~/send_trigger', pulse)
    try:
        rclpy.spin(node)
    except (KeyboardInterrupt, rclpy.executors.ExternalShutdownException):
        pass


if __name__ == '__main__':
    main()
