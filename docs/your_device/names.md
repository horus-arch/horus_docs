# Names That Must Match

The files of a device refer to each other by name. When one name is wrong, nothing is broken, the parts just do not find each
other. **When something does not work, look here first.**

| This name | Is given in | And must be the same in |
|---|---|---|
| joint: `right_knee_sagittal` | the URDF, `<joint name>` | `<ros2_control>` of the URDF, `controllers.yaml`, `behaviors.yaml`, `AtPose` of a tree, `names` of a calibration |
| interface: `position`, `effort`, `force.z` | `<ros2_control>` of the URDF | the driver, `controllers.yaml`, `behaviors.yaml`, `interface` of a calibration |
| device: `my_knee` | the setup, below `devices` | `device` of a step, `/devices/my_knee/...` in `needs` and in topics, the console |
| driver class: `my_knee/KneeSystem` | the plugin file, `<class name>` | `<plugin>` of the URDF |
| library: `my_knee` | `add_library` of the `CMakeLists.txt` | the plugin file, `<library path>` |
| controller: `safety_controller` | `controllers.yaml` | `start` of the device in the setup, when it has one |
| behavior: `curl` | `behaviors.yaml`: in the list `behaviors` **and** as a block | `behavior` of a step |
| tree: `Curl` | the tree file, `<BehaviorTree ID>` | `start`, `recovery` of the setup |
| calibration: `strap_zero` | the setup, below `calibration` | `needs`, `calibration` of a step |
| muscle, segment | the settings of the sensor driver | the names of [human_msgs](../configuration_and_development/contract.md), such as `right_rectus_femoris` |
| setup: `my_knee` | the name of the file in `setups/` | `setup:=` of the launch, `base` of another setup |

## What HORUS says when one is wrong

| Wrong | You see | Where |
|---|---|---|
| the setup | `there is no setup 'my_kneee': there is demo, demo_sensors, demo_sim, ...` | the launch ends |
| a key or a node in the setup | ``` `human`: unknown 'egm', did you mean 'emg'? ``` | the launch ends |
| the settings file of a sensor | `sensors.emg.config: there is no file .../config/emgg.yaml` | the launch ends |
| the program of a sensor | `executable 'emg_drivr.py' not found on the libexec directory ...` | the launch ends |
| the controller | `exo: its controller safety_controler is not loaded yet` | `horus status`, after `waits for` |
| the behavior in a step | `exo has no behavior 'wlak'` | when the protocol starts |
| the device in a step | `there is no device my_exo` | when the protocol starts |
| the calibration in `needs` | `/human/emg has no unit of the calibration 'mcv' yet` | when the protocol starts |
| the calibration in a step | `/human/emg has no calibration 'mcv'` | when the protocol starts |
| the recovery | `Can't find a tree with name: NoSuchRecovery` | when the protocol starts |
| an input of a behavior | `walk: cycle is not an input of walk` | the protocol fails |
| the joint in `AtPose` | `AtPose: the device has no joint knee` | the protocol fails |

## Units

The other thing that must match. Everywhere in HORUS:

| Quantity | Unit |
|---|---|
| angle, speed | rad, rad/s. Only `--limit` of the console and the page use degrees |
| torque, force | Nm, N |
| time | s |
| length, mass | m, kg |
