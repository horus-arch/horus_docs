# Write a Calibration

A calibration collects samples of a sensor for some seconds, calculates a result, and corrects the sensor with it from then on.
HORUS has these:

| Calibration | Finds | For |
|---|---|---|
| `horus_device_calibration/Zero` | the value without load | load cells and torque sensors of a device |
| `horus_device_calibration/Range` | the lowest and the highest value | how far a joint goes |
| `horus_human/EmgMvc` | the highest value of a muscle | EMG |
| `horus_human/ImuStaticPose` | how a sensor sits on its segment | inertial sensors |
| `horus_calibration_core/Typed` | nothing: the operator types it | levels of a stimulation |

Look first whether one of them does it with other settings. When the **calculation** is another one, you write a class. Everything
around it stays: the button on the page, the file of the subject, `needs` of a protocol.

The example: `EmgMvc` takes the single highest value, so one spike of a cable decides. Ours takes the highest **mean of half a
second**.

## 1. The class

It derives from {{ api('horus_calibration_core::ScalarCalibration') }}, because each sample is one number:

```cpp title="src/mvc_mean.cpp"
--8<-- "tutorials/my_study/src/mvc_mean.cpp"
```

| Function | Is called | Does |
|---|---|---|
| `configure` | at the start, and for another subject | reads the settings |
| `begin`, `add` | while it collects | keeps what it needs of the samples |
| `finish` | at the end | the result, or in words why there is none |
| `load` | with a new result, or one from a file | uses it from now on |
| `apply` | for every sample | corrects it |

Two rules:

- `finish` does **not** use the result. Only `load` does. So the operator can select an older one.
- A bad collection gives no result. What `summary` says is what the operator reads, so say what to do about it.

One object works for all muscles: `unit` says which one.

## 2. The plugin

One file names the plugins of the package. `MvcMean` is the second one:

```xml title="plugins.xml"
--8<-- "tutorials/my_study/plugins.xml"
```

It is exported to the package that loads it:

```cmake title="CMakeLists.txt"
pluginlib_export_plugin_description_file(horus_calibration_core plugins.xml)
```

## 3. The setup

```yaml title="setups/my_calibration.yaml"
--8<-- "tutorials/my_study/setups/my_calibration.yaml"
```

`mvc` is only a name. The class is in `type`, and `window` is its own setting.

## 4. Run it

```bash
ros2 launch horus_bringup setup.launch.py setup:=my_calibration
```

```bash
horus subject S01 --create --measure height=1.75 --measure mass=70
```

```bash
horus calibrate /human/emg mvc
```

```text
right_biceps_femoris: 0.198 mV, the highest mean
right_rectus_femoris: 0.196 mV, the highest mean
```

The result is in the folder of the subject, with the name of the class that made it:

```yaml title="subjects/S01/calibrations/human/emg/mvc/right_rectus_femoris/2026-12-31_20-13-32-475.yaml"
node: /human/emg
calibration: mvc
unit: right_rectus_femoris
plugin: my_study/MvcMean
time: 2026-12-31T20:13:32.475
result:
  maximum: 0.00019558694451051104
```

From now on `/human/emg/muscle_activation` is 1 at that mean.

## Other kinds

| Your calibration | Do this |
|---|---|
| is for a sensor of a **device** | the same class. Name it in the `calibration` of the device, with `interface` and `names`, as in [Sensors](../your_device/sensors.md) |
| gives a **limit** of the subject | return the names of its numbers in `numbers()`, and name one as `limit_max` |
| counts only until the sensor starts again | return true in `untilRestart()` |
| needs the whole message and not a number | derive from `Calibration<YourMessage>`, as `ImuStaticPose` does |
| moves the device while it collects | it is the same. A protocol runs it as a [step](a_new_protocol.md), next to a behavior |

All functions are on the page of
[horus_calibration_core](../configuration_and_development/packages/horus_calibration_core.md).
