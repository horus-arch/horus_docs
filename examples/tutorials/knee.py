"""Compare the knee of the device with the knee of the person in it, in one trial of HORUS."""

import sys

from horus_commander import Recording
import numpy as np

JOINT = 'right_knee_sagittal'

trial = Recording(sys.argv[1])
device = trial.table('/devices/exo/joint_states')
person = trial.table('/human/joint_states')

# Both have their own times. Take the angle of the device at the moments of the person.
angle = np.interp(person['time'], device['time'], device[f'{JOINT}/position'])
apart = np.degrees(np.abs(angle - person[f'{JOINT}/position']))
print(f'{len(apart)} angles, {apart.mean():.2f} degrees apart, at most {apart.max():.2f}')
