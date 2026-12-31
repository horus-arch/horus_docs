# Tutorials

Each one does one thing from start to end, on a simulated device. Do the
[Quickstart](../getting_started/quickstart.md) first. For a device of your own begin with
[Set Up Your Device](../your_device/index.md): it goes through all parts in their order.

**Use HORUS**, with no code or a little Python:

| Tutorial | You learn |
|---|---|
| [Calibrate a Subject](a_subject.md) | what is kept for each subject, and how it is loaded again |
| [Record and Read a Trial](a_trial.md) | what a trial has, and how to read it as tables |
| [Record Only Sensors](only_sensors.md) | to record a person before there is a device |
| [Run a Study from Python](a_study_from_python.md) | to move a device with the data of a sensor, from a script |
| [Simulate a Person](a_simulated_person.md) | to try a device on a body with physics, before a person wears it |
| [Send a Trigger](a_trigger.md) | to line up a camera or a force plate that records by itself |

**Set up**, with settings and XML:

| Tutorial | You write |
|---|---|
| [Add a Sensor](a_new_sensor.md) | one entry in the setup, and its driver when there is none yet |
| [Write a Protocol](a_new_protocol.md) | a behavior tree: the steps of the experiment |
| [A Device in Torque](a_device_in_torque.md) | the controllers that make a torque of a position, and carry the weight |
| [Two Devices](two_devices.md) | one setup for both, and a protocol that moves them together |

**Write a plugin**, one C++ class each:

| Tutorial | When |
|---|---|
| [Generator](a_new_generator.md) | no generator makes the movement that you need |
| [Calibration](a_new_calibration.md) | the result has to be calculated in another way |
| [Step of a Protocol](a_new_step.md) | a protocol must wait for something, or decide by something |
| [Joint Angle Method](a_joint_angle_method.md) | you have another way to get the joint angles of the person |

## The package of the tutorials

Most of them are in one package, `my_study`. It is in the repository of this site,
[`examples/tutorials/my_study`](https://github.com/horus-arch/horus_docs/tree/main/examples/tutorials/my_study), and the
pages show its files as they are there. Copy it into your workspace, with the knee of the guide, and build them:

```bash
cp -r horus_docs/examples/tutorials/my_study horus_docs/examples/tutorials/my_knee ~/horus_ws/src/
cd ~/horus_ws && colcon build --packages-select my_study my_knee && source install/setup.bash
```

```bash
ros2 launch horus_bringup setup.launch.py setup:=my_study
```

It has one setup for each tutorial. A setup is found by its name because the package registers its folder `setups`:

```cmake title="CMakeLists.txt"
--8<-- "tutorials/my_study/CMakeLists.txt"
```
