# 6. Sensors

There are two kinds, and they come into HORUS in two ways:

| The sensor | Example | Comes through |
|---|---|---|
| belongs to the **device** | a load cell in the strap, a torque sensor | the driver of the device, one more `<sensor>` |
| belongs to the **person** | EMG, insoles, inertial sensors | a driver of its own, one more line in the setup |

## The load cell of the device

The driver of step 3 gives its value already. In the description it has a name, `strap`, and an interface, `force.z`:

```xml
<sensor name="strap">
  <state_interface name="force.z"/>
</sensor>
```

HORUS records it with everything else. But without load it says 3.7 N, so it needs a **zero**. That is a calibration in the
setup, without code:

```yaml title="setups/my_knee.yaml"
--8<-- "tutorials/my_knee/setups/my_knee.yaml"
```

`Zero` collects for 2 s, and takes the mean. When the value changes by more than `tolerance`, it refuses. Start the motor and the setup
`my_knee` again, and make a subject, because a calibration belongs to one:

```bash
horus subject S01 --create --measure height=1.75 --measure mass=70
```

The strap must hold nothing now, so go home first: a bent knee gives another zero.

```bash
horus actuators my_knee on
```

```bash
horus run Home
```

```bash
horus calibrate /devices/my_knee/calibration strap_zero
```

```text
strap: offset 3.700
```

The result belongs to the subject S01, and is loaded again the next time. Both values are recorded:

| Topic | Value |
|---|---|
| `/devices/my_knee/dynamic_joint_states` | as the driver gives it |
| `/devices/my_knee/calibration/values` | without the offset |

!!! warning "At rest means at rest"
    With the knee bent the shank hangs in the strap, and the same calibration says 24.7 N. HORUS cannot know that. So bring the
    device home first, and write in `hint` what the operator has to do.

`knee_range` is the second calibration: how far the knee of this subject bends. `Range` keeps the highest value, and
`limit_max` makes it a limit of the safety controller. The knee must move for it, so a protocol runs it. It comes in
[step 7](protocol.md).

## A sensor of the person

EMG on two muscles of the thigh. The driver is a program of its own, here the one of
[Add a Sensor](../tutorials/a_new_sensor.md). A second setup adds it to the first one:

```yaml title="setups/my_knee_emg.yaml"
--8<-- "tutorials/my_knee/setups/my_knee_emg.yaml"
```

- **`sensors`** starts the driver, as `/sensors/emg`, with the settings in `config`.
- **`human`** starts the node of HORUS that turns the raw signal into activation, `/human/emg`.
- **`settings`** tells that node which topic it reads, and which calibration it has.

Any driver works that sends a message of `human_msgs`. Which one for which sensor is in
[section 3 of the contract](../configuration_and_development/contract.md).

## Check it

```bash
ros2 launch horus_bringup setup.launch.py setup:=my_knee_emg
```

```bash
horus node
```

```text
  /sensors/emg                        active
  /human/emg                          active
  /devices/my_knee/calibration        active
  /devices/my_knee/generator_server   active
```

```bash
horus calibrate /human/emg mvc
```

```text
right_biceps_femoris: 0.135 mV
right_rectus_femoris: 0.115 mV
```

Next: [7. The protocol](protocol.md)
