# Record Only Sensors

A study often begins without a robot: a person walks with EMG and inertial sensors, and the device comes later. HORUS records
that too, with the same subjects, calibrations and trials. **A setup needs a device or a sensor, not both.**

## 1. Try it

The setup `demo_sensors` has the simulated sensors of the demo, on a person who stands still:

```bash
ros2 launch horus_bringup setup.launch.py setup:=demo_sensors
```

```bash
horus subject S01 --create --measure height=1.75 --measure mass=70
```

```bash
horus calibrate /human/imus pose
```

```bash
horus run Record
```

```text
Record runs. Ctrl-C stops it.
^C
/home/you/horus_data/subjects/S01/trials/2026-12-31_23-04-31
```

`Record` moves nothing and goes on until you press ++ctrl+c++. Then it says where the recording is. On the page it is the button
`Record`, and `Stop and go to standby`.

## 2. With your own sensors

Leave out `devices`, and name the drivers:

```yaml title="setups/my_sensors.yaml"
--8<-- "tutorials/my_study/setups/my_sensors.yaml"
```

What the drivers need is in [Add a Sensor](a_new_sensor.md).

`critical` names the sensors that must work. Without it a recording starts with a warning only, also when nothing is connected, and
you may see that after the person went home. With it the start is refused, and says why:

```text
horus: /sensors/emg has not reported yet
```

A driver in `critical` must say on `/diagnostics` how it is, under its own name. For one that does not, name the node of HORUS that reads
it, such as `/human/emg`.

## 3. A fixed time

A protocol of your own can be one step long:

```xml title="trees/my_sensors.xml"
--8<-- "tutorials/my_study/trees/my_sensors.xml"
```

```bash
ros2 launch horus_bringup setup.launch.py setup:=my_sensors
```

```bash
horus run TenSeconds
```

```text
TenSeconds runs. Ctrl-C stops it.
/home/you/horus_data/subjects/S01/trials/2026-12-31_23-04-52
TenSeconds is done
```

A [trigger](a_trigger.md) for a camera that records by itself is a step before it.

## What is the same, and what is not

| | |
|---|---|
| a sensor that is lost | a warning, and the trial says it. One in `critical` is an emergency stop |
| the emergency stop | ends the protocol. The recording goes on until `horus reset`, at most 10 s, and nothing starts before that |
| the operator | must be there: the page, `horus run` or Python. When it is gone, that is an emergency stop too |
| a step that moves a device | the protocol cannot start, and says `the setup has no device` |

When the device is ready, add it to the setup. The subjects, their calibrations and your scripts stay as they are.
