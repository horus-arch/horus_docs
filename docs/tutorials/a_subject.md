# Calibrate a Subject

HORUS keeps two things for each subject: the measurements of the body, and the results of the calibrations. Both are plain
YAML files, and both are loaded when the subject is selected.

```bash
ros2 launch horus_bringup setup.launch.py setup:=demo
```

## 1. The body

```bash
horus subject S01 --create --measure height=1.75 --measure mass=70
```

With the height and the mass the model of the body is complete. The rest is estimated from a table of proportions, and what
you measure replaces it: `--measure knee_height=0.49`. The names are the fields of `human_msgs/Anthropometrics`.

Select the subject **before** the start of a setup when a driver needs to know it, such as the size of the insoles:

```bash
ros2 launch horus_bringup setup.launch.py setup:=demo subject:=S01
```

## 2. What can be calibrated

```bash
horus calibrate
```

```text
/devices/exo/calibration
  torque_zero       left_knee_sagittal        not calibrated
  torque_zero       right_knee_sagittal       not calibrated
  torque_zero       right_ankle_sagittal      not calibrated
  torque_zero       left_hip_sagittal         not calibrated
  torque_zero       left_ankle_sagittal       not calibrated
  torque_zero       right_hip_sagittal        not calibrated
  interaction_zero  right_thigh_interaction   not calibrated
  load_zero         right_shank_load_cell     not calibrated
  knee_range        left_knee_sagittal        not calibrated
  knee_range        right_knee_sagittal       not calibrated
/human/emg
  mvc               right_rectus_femoris      not calibrated
  mvc               right_biceps_femoris      not calibrated
  mvc               left_rectus_femoris       not calibrated
  mvc               left_biceps_femoris       not calibrated
/human/imus
  pose              pelvis                    not calibrated
  pose              right_upper_leg           not calibrated
  pose              right_lower_leg           not calibrated
  pose              right_foot                not calibrated
  pose              left_upper_leg            not calibrated
  pose              left_lower_leg            not calibrated
  pose              left_foot                 not calibrated
  pose              t8                        not calibrated
```

## 3. Calibrate

A calibration collects data for a moment, and computes a result for each unit: a muscle, a segment, a joint.

```bash
horus calibrate /human/imus pose
```

```text
left_foot: aligned: the strapping corrected by 0.100 rad, it moved by 0.000 rad
left_lower_leg: aligned: the strapping corrected by 0.100 rad, it moved by 0.000 rad
left_upper_leg: aligned: the strapping corrected by 0.100 rad, it moved by 0.000 rad
pelvis: aligned: the strapping corrected by 0.100 rad, it moved by 0.000 rad
right_foot: aligned: the strapping corrected by 0.100 rad, it moved by 0.000 rad
right_lower_leg: aligned: the strapping corrected by 0.100 rad, it moved by 0.000 rad
right_upper_leg: aligned: the strapping corrected by 0.100 rad, it moved by 0.000 rad
t8: aligned: the strapping corrected by 0.100 rad, it moved by 0.000 rad
```

!!! tip "Take the pose before the device moves"
    What the person does during the pose counts as zero: upright, feet parallel, knees and pelvis forward. After a protocol the device
    stands at `home` with bent knees, and every angle would be wrong by that much.

One that a person does, such as the strongest contraction, is the same. Without a unit it does all of them, with one it
repeats that one alone:

```bash
horus calibrate /human/emg mvc --unit right_rectus_femoris
```

```text
right_rectus_femoris: 0.141 mV
```

## 4. Load it again

The next time that the subject is selected, the newest result of every unit is loaded. Nothing has to be done again, with one
exception: **a pose of inertial sensors without a magnetometer counts only until the sensors start again**, because they choose
a new heading at each start. The page says so, and a protocol that needs the pose is refused until then. When all sensors
have one heading, say it in the settings (`common_heading`), and the pose stays.

An older result can be used again. The console lists the saved ones of a unit, the newest first, with a star at the one in
use:

```bash
horus calibrate /human/emg mvc --unit right_rectus_femoris --saved
```

```text
* 1   2026-12-31T22:39:10  maximum: 0.0001412
  2   2026-12-31T22:39:05  maximum: 0.0001412
```

`--load` takes one by its number:

```bash
horus calibrate /human/emg mvc --unit right_rectus_femoris --load 2
```

```text
  1   2026-12-31T22:39:10  maximum: 0.0001412
* 2   2026-12-31T22:39:05  maximum: 0.0001412
```

It stays in use until a new calibration of that unit. The page does the same under `Calibration`, and a program with
`saved_calibrations` and `load_calibration` of the class `Horus`.

## 5. How far the joints go

A device must not bend a joint farther than the subject can. HORUS starts with the mean of healthy adults:

```bash
horus subject S01 --limits
```

```text
right_hip_sagittal               -17.4 normal       130.4 normal
right_knee_sagittal               -1.0 normal       137.7 normal
right_ankle_sagittal             -54.6 normal        12.7 normal
...
```

`normal` means that nobody measured it. For this subject you can **type** it, in degrees:

```bash
horus subject S01 --limit right_knee_sagittal=0:95
```

or **measure** it on the device. In the demo the protocol `KneeRange` does that: the operator moves each knee by hand on the screen `Run`,
through all that the subject takes, and presses `Done`. The device keeps both knees within it from then on, in every behavior.

A joint outside a new limit is brought back into it, slowly, the next time that the device may move.

## Where it is

```
~/horus_data/subjects/S01/
  subject.yaml              the body, how far its joints go, and which insole or strap it uses
  calibrations/human/emg/mvc/right_rectus_femoris/2026-12-31_10-15-32-397.yaml
  trials/
```

What each calibration computes is on the page of its package:
[horus_human](../configuration_and_development/packages/horus_human.md) for EMG and inertial sensors,
[horus_device_calibration](../configuration_and_development/packages/horus_device_calibration.md) for the sensors of a device,
the range of a joint and the limits of a stimulation.
