# Concepts

What the parts of HORUS are, what each one decides, and the words that the rest of this site uses. Read this page first. The
others go deeper into one part each, and can be read in any order.

<div class="grid cards" markdown>

-   :octicons-shield-check-24: **[Modes and Safety](modes_and_safety.md)**

    Who may move a device, what stops it, and what its joints do then.

-   :octicons-workflow-24: **[Protocols](protocols.md)**

    Behavior trees: the steps of an experiment, and what follows when one fails.

-   :octicons-graph-24: **[Behaviors](behaviors.md)**

    From `walk` to a command for each joint, in position or in torque.

-   :octicons-person-24: **[The Person](the_person.md)**

    The subject, the body, the calibrations, and how raw data become joint angles.

-   :octicons-file-directory-24: **[Recording](recording.md)**

    What a trial has, whose time its data have, and what is kept for each subject.

</div>

## The parts

```mermaid
flowchart TB
  operator["<b>Operator</b><br/>page, console or Python"] -->|start, stop, reset| supervisor["<b>Supervisor</b><br/>one mode, the protocols"]
  supervisor -->|behavior| server["<b>Generator server</b><br/>one for each device"]
  supervisor -.->|which devices may move| safety
  server -->|reference| safety["<b>Safety controller</b><br/>limits, stops"]
  safety -->|command| driver["<b>Driver of the device</b><br/>ros2_control"]
  driver -->|joint states, sensors| server
  sensors["<b>Drivers of the sensors</b>"] -->|raw data| human["<b>Calibration</b> and the<br/>state of the person"]
  human --> server
  session["<b>Session</b>"] -->|records every trial| disk[("Folder of the trial")]
```

| Part | What it does | Its page |
|---|---|---|
| Supervisor | has the mode of the whole system, runs the protocols, stops everything when a critical part fails | [horus_supervisor](../configuration_and_development/packages/horus_supervisor.md) |
| Generator server | runs one behavior of a device at a time, and switches its actuators and controllers | [horus_generator_server](../configuration_and_development/packages/horus_generator_server.md) |
| Safety controller | the only one that commands a device: it limits and it stops, inside the control loop | [horus_control](../configuration_and_development/packages/horus_control.md) |
| Calibration nodes | make raw data into data about the person, with a result for each subject | [horus_human](../configuration_and_development/packages/horus_human.md), [horus_device_calibration](../configuration_and_development/packages/horus_device_calibration.md) |
| Body model and estimators | the body of the subject, its joint angles, where it is | [horus_human_description](../configuration_and_development/packages/horus_human_description.md), [horus_estimators](../configuration_and_development/packages/horus_estimators.md) |
| Session | keeps the subject, records the trials | [horus_session](../configuration_and_development/packages/horus_session.md) |
| Lifecycle manager | brings the drivers and nodes up in order, and one of them back alone | [horus_lifecycle_manager](../configuration_and_development/packages/horus_lifecycle_manager.md) |
| Launcher | reads a setup, and starts and stops it | [horus_launcher](../configuration_and_development/packages/horus_launcher.md) |

Each part is a program of its own. When one crashes, the others see it, and stop the devices when that is needed.

## What happens when you start a protocol

You type `horus run Walk`, or press `Start` on the page. Then:

1. **The supervisor decides.** Is the mode `STANDBY`? Are the actuators on, the calibrations there, the recorder ready? If not, it
   refuses, and says why. Nothing has happened yet.
2. **It goes to `RUN`,** and says which devices may move: those that the steps of this protocol name.
3. **The session opens a trial,** a folder with everything that this run used. The recorder writes from the first moment.
4. **The first step of the tree** asks the generator server of the device for a behavior, such as `home`.
5. **The generator server** makes a new reference 100 times per second: a value for each joint, by its name.
6. **The safety controller** checks each of them, 500 times per second in the demo: is this device allowed to move, is the value inside the range,
   is anybody pressing the emergency stop? Then it writes the command to the driver.
7. **The last step is done.** The supervisor goes back to `STANDBY`, the device is idle, and the session closes the trial.

At every moment each part can say no, and each says why. That reason is what `horus status`, the page and the trial show.

## The words

| Word | Meaning |
|---|---|
| **Device** | what has actuators: an exoskeleton, a stimulator. HORUS drives it through [ros2_control](https://control.ros.org/jazzy/index.html) |
| **Sensor** | what measures and moves nothing. Its driver is a node that publishes raw data in SI units |
| **Setup** | one file: the devices, the sensors, the protocols, and their settings. Only one runs at a time |
| **Protocol** | a behavior tree that the operator can start, such as `Walk` |
| **Program** | the same from your own Python script, under the same rules |
| **Behavior** | something that a device can do, by a name: `home`, `walk`. It is a generator with its settings |
| **Generator** | the plugin that computes a behavior: from a time and from what is measured, the next value for each joint |
| **Reference** | what a behavior wants of a joint now. It becomes a command only after the safety controller let it pass |
| **Subject** | the person. The body measurements, the limits and the calibrations are kept for each |
| **Calibration** | finds values for a subject, such as the EMG of the strongest contraction. A plugin computes it |
| **Trial** | the folder of one run of a protocol or a program: its recording, and everything that it used |
| **Mark** | a moment of a trial that the operator wants to find again |

## The names

These hold everywhere, so that a behavior, a sensor or a script that was made for one device works on another.

**Joints** are named `<side>_<joint>_<plane>`, the same for a device and for the person:

| Plane | Positive, the same on both sides | For example |
|---|---|---|
| `sagittal` | flexion; at the ankle, toes up | `right_knee_sagittal` |
| `frontal` | abduction, away from the middle | `left_hip_frontal` |
| `transverse` | internal rotation | `right_hip_transverse` |

Zero is standing upright. A device whose encoder counts the other way corrects that in its driver, once.

**Topics** say whose they are:

| Begins with | What it is |
|---|---|
| `/devices/<device>/` | a device, its controllers, its behaviors |
| `/sensors/<sensor>/` | raw data, as the driver measured them |
| `/human/` | about the person: calibrated, or calculated |
| `/horus/` | HORUS itself: the mode, the session, the launcher |

**Units** are SI: radians, newton metres, volts, seconds. Only what a person types or reads may be in degrees, and says so.

**Messages** are the standard ones of ROS where they exist. What is about a person is in `human_msgs`, a package without HORUS. What
is only between the parts of HORUS is in [horus_msgs](../configuration_and_development/interfaces/index.md).

## Where HORUS ends

- **It has no control law for your device.** Gains, tolerances and rates are settings, and whoever sets them knows the device.
  HORUS limits the result, records it, and stops.
- **It is not a safety function.** A device needs a firmware that makes it safe when the computer fails, and a physical button
  that cuts its power.
- **Its core names no device and no sensor.** Those live in packages of their own, which depend on HORUS and never the other way.
