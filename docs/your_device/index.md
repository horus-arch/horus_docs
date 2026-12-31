# Set Up Your Device

From a drawing to a device that runs an experiment, in seven steps. All pages use the same example, a **knee exoskeleton with
one motor** and a load cell in its strap. Its package is called `my_knee`.

You need no hardware: a small program stands for the motor. When you replace it by a real one, only step 3 changes.

| Step | You have at the end | You write |
|---|---|---|
| [1. The description](description.md) | the joints, with names and limits that HORUS understands | a URDF |
| [2. The package](package.md) | a device that moves, without a driver | nothing: `horus new` makes it |
| [3. The driver](driver.md) | the motor follows, and its faults stop HORUS | one C++ class |
| [4. Limits and stops](limits.md) | you decided what the joint does after a stop | some lines of settings |
| [5. Behaviors](behaviors.md) | the movements of the device | settings |
| [6. Sensors](sensors.md) | the load cell and the EMG of the person, calibrated | settings |
| [7. The protocol](protocol.md) | an experiment that one command starts | a behavior tree |

Every step ends with **Check it**: a command, and what it must print. Go on only when it does.

When two files do not fit together, look at [Names That Must Match](names.md). It is the most frequent mistake.

## Before you start

- HORUS is [installed](../getting_started/installation.md), and you did the [Quickstart](../getting_started/quickstart.md).
- You can read a [URDF](https://docs.ros.org/en/jazzy/Tutorials/Intermediate/URDF/URDF-Main.html). For step 3 you can write a
  little C++.

## The finished package

It is in the repository of this site,
[`examples/tutorials/my_knee`](https://github.com/horus-arch/horus_docs/tree/main/examples/tutorials/my_knee). The pages show its
files as they are there. To look at the result first:

```bash
cp -r horus_docs/examples/tutorials/my_knee horus_docs/examples/tutorials/my_study ~/horus_ws/src/
cd ~/horus_ws && colcon build --packages-select my_knee my_study && source install/setup.bash
```

## What if my device is different?

| Your device | What changes |
|---|---|
| has more joints | more joints in step 1. The wizard of step 2 asks for each |
| is commanded in torque | answer `torque` in step 2, and read [A Device in Torque](../tutorials/a_device_in_torque.md) |
| already has a ros2_control driver | put its `<ros2_control>` part into the URDF, and skip step 3 after reading its table of rules |
| is a stimulator, with no joints | its channels are `<gpio>` in the description, see step 4 |
| is worn together with another one | set up each alone, then read [Two Devices](../tutorials/two_devices.md) |
