# Add a Sensor

A sensor is a node, the driver, that publishes raw data. HORUS calibrates it for the subject, records it and shows it. The
driver needs nothing of HORUS. Only its messages are a must; the rest is recommended, and adds something:

| Rule | | Why |
|---|---|---|
| Its topics are private, `~/emg`, and the message is one of `human_msgs` or `sensor_msgs` | must | then every node that knows the message can use the sensor |
| Raw data in SI units, not calibrated for a person | must | the calibration can change later, and the recording stays right |
| `header.stamp` is the time of the first sample, not of the message | must | the sensors of a trial can be compared |
| It is a lifecycle node: it connects in `configure`, and sends in `activate` | recommended | HORUS starts, stops and restarts it without a new process |
| It says on `/diagnostics` how it is | recommended | a sensor that is lost is seen at once |
| What it does for the operator, such as a calibration of its own, is a `std_srvs/Trigger` | optional | it becomes a button |

## 1. The driver

This one is in Python, and invents an EMG signal. In a real one `on_configure` opens the link to the sensor, and `send`
gives what it read:

```python title="scripts/emg_driver.py"
--8<-- "tutorials/my_study/scripts/emg_driver.py"
```

Its settings are in a file of its own. HORUS passes the file on and never looks inside:

```yaml title="config/emg.yaml"
--8<-- "tutorials/my_study/config/emg.yaml"
```

## 2. The setup

A sensor is one line in a setup. This one takes everything of the setup `demo`, but its simulated sensors:

```yaml title="setups/my_study.yaml"
--8<-- "tutorials/my_study/setups/my_study.yaml"
```

The key, `emg`, is the name of the sensor: its node becomes `/sensors/emg`, and its data `/sensors/emg/emg`. `human` lists
the nodes about the person: `emg` there is the one of HORUS that filters this data and gives the activation of each muscle.

## 3. Look at the data

```bash
ros2 launch horus_bringup setup.launch.py setup:=my_study
```

```bash
horus node
```

```text
  /sensors/emg                        active
  /human/emg                          active
  /devices/exo/calibration            active
  /devices/exo/generator_server       active
```

```bash
ros2 topic hz /sensors/emg/emg
```

```text
average rate: 50.020
    min: 0.017s max: 0.022s std dev: 0.00088s window: 52
```

Stop the sensor and start it again, as when its battery is changed. This is no fault while nothing moves:

```bash
horus node /sensors/emg stop
horus node /sensors/emg start
```

## 4. A driver of somebody else, and buttons

A driver that is no lifecycle node works too, with `lifecycle: false`. HORUS starts its program with the setup, and cannot
stop it alone. `remap` puts its topic under the name of the sensor, when it is not there:

```yaml
sensors:
  emg:
    package: some_emg_driver
    executable: emg_node
    lifecycle: false
    remap: {emg_data: /sensors/emg/emg}
```

A service of a driver becomes a button on the page with `buttons`, as in the setup `demo`:

```yaml
    buttons:
      Calibrate gyroscopes:
        service: /sensors/imus/calibrate
        hint: Every sensor still for 3 s, on the body or on a table.
```

The console has the same buttons. With the setup `demo`:

```bash
horus sensor
```

```text
/sensors/emg
/sensors/imus
  Calibrate gyroscopes  Every sensor still for 3 s, on the body or on a table.
/sensors/insoles
```

```bash
horus sensor imus "Calibrate gyroscopes"
```

```text
Every sensor still for 3 s, on the body or on a table.
7 sensors, largest offset 0.035 rad/s
```

## 5. When the sensor is no EMG

| The sensor | What you add |
|---|---|
| has a message in `human_msgs`, and a node of HORUS that calibrates it (EMG, inertial sensors) | nothing |
| has a message, and needs another calculation | a [calibration](a_new_calibration.md) |
| gives data that is calibrated already, such as joint angles | nothing: name its topic in the setup with `remap`, as the test setup [`suit`](https://github.com/horus-arch/horus/blob/main/horus_system_tests/setups/suit.yaml) does |
| is part of a device | an interface in the URDF of the device, see [Sensors](../your_device/sensors.md) of the guide |
