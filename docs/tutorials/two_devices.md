# Two Devices

An exoskeleton for the leg and one for the arm, or an exoskeleton and a stimulator. In HORUS that is one setup with two entries
below `devices`. Each keeps its own package, driver, limits and behaviors, and knows nothing of the other.

What they share: **one operator, one emergency stop, one trial.**

The example takes the [knee of the guide](../your_device/index.md) and adds an arm with a stimulation channel, which is one of the
simulated devices of HORUS.

## 1. The setup

```yaml title="setups/knee_and_arm.yaml"
--8<-- "tutorials/my_knee/setups/knee_and_arm.yaml"
```

The knee comes from `base`. The names below `devices` become part of every topic: `/devices/my_knee/...` and
`/devices/arm/...`. Two joints with the same name are no problem, because each is in its own device.

## 2. The protocols

```xml title="trees/knee_and_arm.xml"
--8<-- "tutorials/my_knee/trees/knee_and_arm.xml"
```

- With two devices **every step needs `device`**. Without it the protocol is refused.
- `Parallel` runs its steps at the same time. Two devices that move together are two steps in it.
- **Only the devices that a protocol names may move.** While `KneeOnly` runs, the safety controller of the arm lets nothing pass, whoever sends
  it.

## 3. Run it

The motor of the knee is the program of [step 3](../your_device/driver.md#a-motor-to-try-it-with) of the guide:

```bash
ros2 run my_knee knee_firmware.py
```

```bash
ros2 launch horus_bringup setup.launch.py setup:=knee_and_arm
```

Each device has its own actuators, and they are off at the start:

```bash
horus actuators my_knee on
```

```bash
horus run Home
```

```text
horus: arm: the actuators are off
```

```bash
horus actuators arm on
```

```bash
horus calibrate /devices/my_knee/calibration strap_zero
```

```bash
horus run Both
```

```text
Both runs. Ctrl-C stops it.
/home/you/horus_data/subjects/no_subject/trials/2026-12-31_20-19-51
Both is done
```

One trial has the data of both.

### The emergency stop is for both

Start `Both` again, and in another terminal:

```bash
horus estop
```

```bash
horus device my_knee && horus device arm
```

```text
my_knee: stopped: emergency stop
  right_knee_sagittal          1.247 rad
arm: stopped: emergency stop
  right_elbow_sagittal         1.121 rad
```

A fault of one device stops the other one too. A person wears both.

## A device that is not needed today

Switch its actuators off. Protocols that do not name it still run; the others say `arm: the actuators are off`. If it is not
connected at all, write a setup without it: `devices: {arm: null}` takes it out of its `base`. `Both` then says
`there is no device arm`.

## On two computers

HORUS runs on one computer. A device with its own computer keeps its control loop there: its driver in HORUS then talks to it over the
network, as the driver of the guide does.
