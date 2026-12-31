#!/usr/bin/env python3
"""
Stand for the motor of the knee and its firmware, so that the driver can be tried without them.

Type h and Enter: the motor gets too hot. Ctrl-C: it is unplugged.
"""

import math
import select
import socket
import struct
import sys
import time

OFF, MOVE, CLEAR = 0, 1, 2
STRAIGHT = 12.0  # what the encoder says when the knee is straight [deg]; bending counts down
SILENT = 0.1  # the motor switches itself off after this time without a message [s]


def main():
    """Answer every message of the computer with what the motor measures."""
    link = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    link.bind(('127.0.0.1', 5005))
    bend = speed = 0.0  # of the knee [deg, deg/s]
    on = fault = False
    last = time.monotonic()
    print('the motor waits', flush=True)
    while True:
        ready, _, _ = select.select([link, sys.stdin], [], [], SILENT)
        if sys.stdin in ready and sys.stdin.readline().strip() == 'h':
            fault = True
            print('too hot: a fault', flush=True)
        if link not in ready:
            if on and time.monotonic() - last > SILENT:
                on = False
                print('no message any more: off', flush=True)
            continue
        message, computer = link.recvfrom(64)
        ask, target = struct.unpack('<Bf', message)
        now = time.monotonic()
        step, last = min(now - last, 0.02), now
        fault = fault and ask != CLEAR
        if on != (ask == MOVE and not fault):
            on = not on
            print('on' if on else 'off', flush=True)

        goal = STRAIGHT - target if on else 0.0  # without the motor the leg falls straight
        speed = max(-170.0, min(170.0, (goal - bend) / (0.03 if on else 0.3)))
        bend += speed * step
        weight = math.sin(math.radians(bend))
        torque = 8.0 * weight if on else 0.0
        strap = 3.7 + 25.0 * weight  # its load cell was never zeroed
        link.sendto(
            struct.pack('<Bffff', fault, STRAIGHT - bend, -speed, -torque, strap), computer
        )


if __name__ == '__main__':
    try:
        main()
    except KeyboardInterrupt:
        print('unplugged')
