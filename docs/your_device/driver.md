# 3. The Driver

The driver is the only code that knows your motor. ros2_control loads it and calls it in every control cycle: `read()` brings
what the motor measures, `write()` sends what it has to do.

```mermaid
flowchart LR
  safety["safety controller"] -- "position [rad]" --> driver["<b>driver</b><br/>knee_system.cpp"]
  driver -- "target [deg]" --> motor["motor and its firmware"]
  motor -- "angle, speed, torque, load cell, fault" --> driver
  driver -- "the same in rad and Nm" --> safety
```

Does your motor have a ros2_control driver already? Then only compare it with the table below.

## What HORUS expects of it

| The driver must | Because | In the example |
|---|---|---|
| use radians, Nm and the signs of [step 1](description.md) | behaviors and limits are the same for every device | `position()` |
| stay off after it connects | nothing moves by surprise | `on_configure()` |
| begin where the joint is | the first command must not be a jump | `on_activate()` |
| give "not a number" for a value that did not arrive | an old value looks like a joint that stands still | `read()` |
| return `ERROR` when the motor is silent, and `DEACTIVATE` when it reports a fault | HORUS stops, and can bring it back with a reset | `read()`, `write()` |
| send no torque to a joint that nobody commands | nothing pushes the leg after its controller is gone | `perform_command_mode_switch()` |
| never wait | the control loop has 2 ms for everything | `MotorLink` |

And one for the **firmware**: when no message arrives any more, it switches the motor off **by itself**. A computer can crash, and
then no program of HORUS can help.

The complete list is section 2 of the [contract](../configuration_and_development/contract.md).

## The link

First the part that depends on the motor: how a message is sent and received. This one is UDP. For CAN or a serial port, write
the same functions with other calls.

??? example "src/motor_link.hpp"

    ```cpp
    --8<-- "tutorials/my_knee/src/motor_link.hpp"
    ```

## The driver, part by part

**Units and signs** are in one line. The numbers are in the description, so another knee needs no other code:

```cpp title="src/knee_system.cpp"
--8<-- "tutorials/my_knee/src/knee_system.cpp:units"
```

**Switching on** clears an old fault, and puts the command where the joint is:

```cpp title="src/knee_system.cpp"
--8<-- "tutorials/my_knee/src/knee_system.cpp:activate"
```

**The control loop** is these two functions:

```cpp title="src/knee_system.cpp"
--8<-- "tutorials/my_knee/src/knee_system.cpp:loop"
```

**A joint that nobody commands** gets no torque. ros2_control says here which interfaces a controller takes and gives back:

```cpp title="src/knee_system.cpp"
--8<-- "tutorials/my_knee/src/knee_system.cpp:claim"
```

??? example "The whole file"

    ```cpp title="src/knee_system.cpp"
    --8<-- "tutorials/my_knee/src/knee_system.cpp"
    ```

## Put it into the package

Three files say that the driver exists. A plugin file:

```xml title="my_knee_plugins.xml"
--8<-- "tutorials/my_knee/my_knee_plugins.xml"
```

The build, where `project(my_knee)` had only folders to install before:

```cmake title="CMakeLists.txt"
--8<-- "tutorials/my_knee/CMakeLists.txt"
```

And the description. The stand-in is replaced by the driver with its settings:

```xml title="urdf/my_knee.urdf.xacro"
--8<-- "tutorials/my_knee/urdf/my_knee.urdf.xacro"
```

`package.xml` needs the four packages that the `CMakeLists.txt` finds, as `<depend>`.

!!! tip "The wizard can write the last one"
    Before you change the description by hand, run `horus new ~/horus_ws/src/my_knee` and answer `my_knee/KneeSystem` for the driver.
    It writes the `<plugin>` line. Parameters such as `zero` you add yourself, and from then on it leaves the file alone.

## A motor to try it with

This program answers as the motor would. It has the errors of a real one: its encoder counts backwards and says 12° when the
knee is straight, and its load cell was never zeroed.

??? example "scripts/knee_firmware.py"

    ```python
    --8<-- "tutorials/my_knee/scripts/knee_firmware.py"
    ```

## Check it

Build, and start the motor:

```bash
cd ~/horus_ws && colcon build --packages-select my_knee && source install/setup.bash
```

```bash
ros2 run my_knee knee_firmware.py
```

In a second terminal HORUS, and in a third one the commands:

```bash
ros2 launch horus_bringup setup.launch.py setup:=my_knee
```

```bash
horus actuators my_knee on
```

```bash
horus run Home
```

```text
Home runs. Ctrl-C stops it.
/home/you/horus_data/subjects/no_subject/trials/2026-12-31_19-57-20
Home is done
```

### A fault

In the terminal of the motor type ++h++ and ++enter++: it gets too hot, and switches itself off. HORUS is in emergency stop at once:

```bash
horus status
```

```text
EMERGENCY_STOP: my_knee: the hardware 'my_knee' is inactive
  subject    none
  fault      my_knee: the hardware 'my_knee' is inactive
  ...
```

`horus reset` activates the driver again, which clears the fault, and the motor can move.

### An unplugged motor

Stop the motor with ++ctrl+c++. The reason is another one, `the hardware 'my_knee' is unconfigured`: the link is lost. A
reset does not help until the motor is back:

```bash
horus reset
```

```text
horus: my_knee: the hardware 'my_knee' cannot be activated
```

Start the motor again, and `horus reset` works.

### A computer that crashes

The most important check of all, and the one for your **own firmware**. Kill the control loop while the actuators are on:

```bash
kill -9 $(pgrep -x ros2_control_no)
```

The motor notices it by itself, and says:

```text
no message any more: off
```

!!! danger "The first time on the real motor"
    Without a person, the joint free to move, `effort` in the URDF very low, and a hand on the button that cuts the power. Do the
    three checks above first. Only then let a behavior move it.

Next: [4. Limits and stops](limits.md)
