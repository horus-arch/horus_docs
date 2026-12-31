#!/usr/bin/env python3
"""The driver of an EMG sensor. It invents its signal: a real one reads it from its sensor."""

import math
import random

from diagnostic_msgs.msg import DiagnosticArray, DiagnosticStatus
from human_msgs.msg import Emg, EmgArray, Muscle
import rclpy
from rclpy.duration import Duration
from rclpy.lifecycle import LifecycleNode, TransitionCallbackReturn

RATE = 50  # messages per second


class EmgDriver(LifecycleNode):
    """A sensor in HORUS: a lifecycle node that publishes raw data in SI units."""

    def __init__(self):
        """Read the settings from the file of the driver."""
        super().__init__('emg')
        self.muscles = self.declare_parameter('muscles', ['right_soleus']).value
        self.sample_rate = self.declare_parameter('sample_rate', 1000.0).value

    def on_configure(self, state):
        """Connect to the sensor. Return FAILURE when it is not there: it can be tried again."""
        self.data = self.create_publisher(EmgArray, '~/emg', 10)
        self.diagnostics = self.create_publisher(DiagnosticArray, '/diagnostics', 10)
        return TransitionCallbackReturn.SUCCESS

    def on_activate(self, state):
        """Start to send."""
        self.sent = 0
        self.timers_ = [
            self.create_timer(1.0 / RATE, self.send),
            self.create_timer(1.0, self.say_how_it_is),
        ]
        return super().on_activate(state)

    def on_deactivate(self, state):
        """Stop to send, and stay connected."""
        for timer in self.timers_:
            self.destroy_timer(timer)
        return super().on_deactivate(state)

    def on_cleanup(self, state):
        """Disconnect."""
        self.destroy_publisher(self.data)
        self.destroy_publisher(self.diagnostics)
        return TransitionCallbackReturn.SUCCESS

    def send(self):
        """Send the samples since the last message, of all muscles together."""
        count = int(self.sample_rate / RATE)
        now = self.get_clock().now()
        first = (now - Duration(seconds=(count - 1) / self.sample_rate)).to_msg()
        contraction = 0.5 + 0.5 * math.sin(now.nanoseconds * 1e-9)  # 0 to 1, slowly
        msg = EmgArray()
        msg.header.stamp = first
        for name in self.muscles:
            side, muscle = name.split('_', 1)
            channel = Emg()
            channel.header.stamp = first  # the time of the first sample
            channel.name = name
            channel.muscle.side = Muscle.SIDE_RIGHT if side == 'right' else Muscle.SIDE_LEFT
            channel.muscle.name = muscle
            channel.sample_rate = self.sample_rate
            channel.voltage = [random.gauss(0.0, 2e-4 * contraction) for _ in range(count)]  # [V]
            channel.quality = 1.0
            msg.channels.append(channel)
        self.data.publish(msg)
        self.sent += 1

    def say_how_it_is(self):
        """Report once per second, so that a sensor that is lost is seen."""
        good = self.sent > 0.8 * RATE
        status = DiagnosticStatus(name=self.get_fully_qualified_name(), hardware_id='emg')
        status.level = DiagnosticStatus.OK if good else DiagnosticStatus.WARN
        status.message = f'{self.sent} messages per second'
        self.sent = 0
        msg = DiagnosticArray(status=[status])
        msg.header.stamp = self.get_clock().now().to_msg()
        self.diagnostics.publish(msg)


def main():
    """Run the node until it is stopped."""
    rclpy.init()
    try:
        rclpy.spin(EmgDriver())
    except (KeyboardInterrupt, rclpy.executors.ExternalShutdownException):
        pass


if __name__ == '__main__':
    main()
