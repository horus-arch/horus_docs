# Simulate a Person

In the setup `demo_sim` the device does not only move: it moves somebody. MuJoCo simulates the exoskeleton and the legs of
a person, tied together with soft straps. The inertial sensors are on the person, and a load cell is in a strap.

```bash
ros2 launch horus_bringup setup.launch.py setup:=demo_sim
```

![The exoskeleton around the legs of the simulated person](../assets/images/simulated_person.webp)

## 1. Calibrate as with a person

The sensors sit on the legs in some way, and their zero is not known. So the person stands still, and is calibrated. Do it right after
the start: after a protocol the knees are a little bent, and that pose would count as zero.

```bash
horus calibrate /human/imus pose
horus calibrate /devices/exo/calibration load_zero
```

```text
left_foot: aligned: the strapping corrected by 0.040 rad, it moved by 0.000 rad
left_lower_leg: aligned: the strapping corrected by 0.001 rad, it moved by 0.000 rad
left_upper_leg: aligned: the strapping corrected by 0.001 rad, it moved by 0.000 rad
pelvis: aligned: the strapping corrected by 0.000 rad, it moved by 0.000 rad
right_foot: aligned: the strapping corrected by 0.040 rad, it moved by 0.000 rad
right_lower_leg: aligned: the strapping corrected by 0.001 rad, it moved by 0.000 rad
right_upper_leg: aligned: the strapping corrected by 0.001 rad, it moved by 0.000 rad
right_shank_load_cell: offset 1.327
```

## 2. Walk

```bash
horus run Walk
```

Now there are two knees. The one of the device, and the one of the person, measured by the inertial sensors:

```bash
ros2 topic echo --once /devices/exo/joint_states
ros2 topic echo --once /human/joint_states
```

They differ a little, because the straps give way. That difference, and the force in the strap, are what a controller for a
person has to live with, and what a device that only repeats its command never shows.

## What this person is not

It is relaxed: no muscles, no EMG, no insoles. The pelvis is held as in a harness, and there is no floor. The straps were
chosen, not measured. So use it to find mistakes, not to predict what a person feels. The numbers are on the page of
[horus_sim](../configuration_and_development/packages/horus_sim.md).

## Your own device

The model is [`mujoco/person.xml`](https://github.com/horus-arch/horus/blob/main/horus_sim/mujoco/person.xml).
Replace the bodies of the exoskeleton with those of your device, keep the straps between its cuffs and the segments of the
person, and name the file in the URDF of the device.
