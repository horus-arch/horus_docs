# 7. The Protocol

A protocol is what the operator starts: the steps of the experiment in their order. It is a **behavior tree**, an XML file:

```xml title="trees/my_knee.xml"
--8<-- "tutorials/my_knee/trees/my_knee.xml"
```

`Curl` in words: go home, see that the knee is straight, bend it five times, go home. When one step fails, the protocol
fails.

`KneeRange` does two things at the same time: the calibration collects while the operator bends the knee with a slider. It ends when
one of them does.

## Which ones can be started

That is the last part of the [setup](sensors.md#the-load-cell-of-the-device):

```yaml
protocols:
  files: [trees/my_knee.xml]
  start:
    - Home: {record: false}
    - Curl: {recovery: GoHome, needs: [/devices/my_knee/calibration/strap_zero]}
    - KneeRange
    - Manual
```

| Key | Meaning |
|---|---|
| `record: false` | a run is not saved. Without it every run is a trial |
| `recovery` | the tree that runs by itself when this one failed. Not after an emergency stop |
| `needs` | calibrations without which it does not start |

`GoHome` is not in the list, so the operator does not see it.

## Check it

Start the motor and the setup, select a subject that is new, and try to begin:

```bash
ros2 launch horus_bringup setup.launch.py setup:=my_knee
```

```bash
horus subject S02 --create --measure height=1.75 --measure mass=70
```

```bash
horus actuators my_knee on
```

```bash
horus run Curl
```

```text
horus: not calibrated: /devices/my_knee/calibration strap_zero strap
```

That is `needs`. Calibrate, and set a limit of 60° for this subject:

```bash
horus calibrate /devices/my_knee/calibration strap_zero
```

```bash
horus subject S02 --limit right_knee_sagittal=0:60
```

```bash
horus run Curl
```

```text
Curl runs. Ctrl-C stops it.
/home/you/horus_data/subjects/S02/trials/2026-12-31_20-34-00
Curl is done
```

The curve of `curl` goes to 1.25 rad, which is 72°. Did the limit hold? Everything is recorded, so look. Export the joint and
the load cell of the newest trial:

```bash
horus export $(ls -d ~/horus_data/subjects/S02/trials/* | tail -1) --topics 'joint_states$|calibration/values'
```

```text
devices.my_knee.calibration.values.csv: 12458 rows
devices.my_knee.dynamic_joint_states.csv: 12457 rows
devices.my_knee.joint_states.csv: 12457 rows
/home/you/horus_data/subjects/S02/trials/2026-12-31_20-34-00/export
```

The highest value of `right_knee_sagittal/position` is 1.047 rad: exactly 60°.

## With the page

Open `http://localhost:8080`, and start `KneeRange` on the screen **Run**. Bend the knee with the slider, as far as the subject
takes it, and press **Done** in the card `The protocol calibrates`:

![The screen Run while KneeRange runs: a slider for the knee](../assets/images/knee_range.webp)

From then on this subject has a measured limit, and `Curl` stays inside it.

## You have a device

What is next depends on what you study:

| You want | Read |
|---|---|
| to save, mark and read trials | [Record and Read a Trial](../tutorials/a_trial.md) |
| to control it from a script | [Run a Study from Python](../tutorials/a_study_from_python.md) |
| a movement of your own | [Write a Generator](../tutorials/a_new_generator.md) |
| the joint in torque, with the weight of the leg carried | [A Device in Torque](../tutorials/a_device_in_torque.md) |
| to try it on a body with physics before a person wears it | [Simulate a Person](../tutorials/a_simulated_person.md) |
| to start another system with a pulse | [Send a Trigger](../tutorials/a_trigger.md) |
