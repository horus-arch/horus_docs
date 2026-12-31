"""Read a trial of HORUS: what happened, and the angles of a joint of the device."""

from pathlib import Path
import sys

from rclpy.serialization import deserialize_message
import rosbag2_py
from sensor_msgs.msg import JointState
import yaml

TOPIC, JOINT = '/devices/exo/joint_states', 'right_knee_sagittal'

folder = Path(sys.argv[1])
trial = yaml.safe_load((folder / 'trial.yaml').read_text())
print(trial['protocol'], trial['outcome'], [mark['text'] for mark in trial['marks']])

reader = rosbag2_py.SequentialReader()
reader.open_uri(str(folder / trial['recording']['file']))
reader.set_filter(rosbag2_py.StorageFilter(topics=[TOPIC]))
angles = []
while reader.has_next():
    _, data, _ = reader.read_next()
    msg = deserialize_message(data, JointState)
    angles.append(msg.position[msg.name.index(JOINT)])
print(f'{len(angles)} messages, {JOINT} from {min(angles):.2f} to {max(angles):.2f} rad')
