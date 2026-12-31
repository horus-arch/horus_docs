# Behaviors

A behavior is something that a device can do, by a name: `home`, `walk`, `assist`. This page follows one from its name to the
actuator, and says what changes when the device is commanded in torque.

## From a name to an actuator

```mermaid
flowchart LR
  who["a protocol, a program,<br/>or horus move"] -->|"walk"| server["<b>Generator server</b><br/>100 per second"]
  server --- plugin["generator<br/>(a plugin)"]
  server -->|"a reference<br/>for each joint"| safety["<b>Safety controller</b><br/>in the control loop"]
  safety -->|command| driver["driver"]
  driver -->|"where the joints are"| server
```

| | Who writes it | Where it is |
|---|---|---|
| the **generator**: how a movement is computed | a programmer, once | a C++ class, loaded as a plugin |
| the **behavior**: a generator with its numbers | who knows the device | `behaviors.yaml` of the device |
| the **step**: when it is done, how fast, how long | who designs the experiment | a protocol, or a Python script |

So a new movement is mostly a few lines of settings, and no code:

```yaml
home:
  generator: horus_generators/Waypoints
  times: [3.0]                               # be there after 3 s
  arrive_tolerance: 0.1                      # or fail [rad]
  commands: [right_knee_sagittal/position]
  right_knee_sagittal/position: {points: [0.1]}
```

## The generators that exist

| Generator | What it does | Use it for |
|---|---|---|
| `horus_generators/Waypoints` | goes smoothly through one or more points, and ends | home, sit, stand |
| `horus_generators/Pattern` | repeats a curve | walking |
| `horus_generators/Guide` | pulls the joints softly along a curve, with a torque | assistance |
| `horus_generators/Manual` | takes the values that the operator gives while it runs | to move a joint by hand, to find a stimulation current |

Their settings are on the page of [horus_generators](../configuration_and_development/packages/horus_generators.md).
When none fits, [write your own](../tutorials/a_new_generator.md): it sees the positions, the velocities, the torques and every
other value of the device in each step.

## Inputs

An input is a number that a behavior takes with its start, and again while it runs: how much it assists, after how many
cycles it ends. So one `assist` serves every level of a study.

```bash
horus move exo walk --input cycles=3
```

The same number can be given by a protocol, a Python script, or the operator on the page while the person walks. HORUS
refuses an input that the behavior does not have, and records the ones that were used.

The **speed** is not an input: every behavior has it. It is a share, where `0.5` is half as fast and `0` waits.

## One at a time

A device runs one behavior at a time. A new one replaces the one that runs, and goes on from its last command, so there is no
jump. A command that the new behavior does not name gets its `on_idle`: a stimulation ends when the next behavior does not
ask for it.

## How a behavior ends

| Why | Result | What the protocol does |
|---|---|---|
| it is over, or was asked to finish | success | the next step |
| it could not do it: the joint did not arrive, the sensors went silent | failure, with the reason | its recovery |
| somebody stopped it, or a new one replaced it | cancelled | ends, or goes on with the new one |

A device that does not follow is no failure by itself: a joint that is soft on purpose never follows exactly. **A behavior that must
arrive says so** in its settings, with `arrive_tolerance`.

## Position, torque, and everything between

A joint can take more than a position. What a behavior gives is written `<name>/<interface>`:

| Command | Unit | Meaning |
|---|---|---|
| `right_knee_sagittal/position` | rad | the joint goes there |
| `right_knee_sagittal/effort` | Nm | the joint pushes this much |
| `right_knee_sagittal/stiffness` | Nm/rad | a gain of a motor that has a spring in its firmware |
| `right_biceps_brachii/current` | A | a stimulation channel |

HORUS has no list of them. Whatever the driver of the device takes can be commanded, limited and recorded under its name.

### A position on a device in torque

Often a behavior gives positions, and the motor takes torques. Then a controller stands between the two. HORUS uses the
stock ones of ros2_control, and has none of its own:

```mermaid
flowchart LR
  server["Generator server<br/>walk"] -->|position| pid["pid_controller<br/>(stock)"]
  pid -->|torque| safety["Safety controller"]
  safety -->|torque| driver["driver"]
```

The device names this controller once, and every behavior in position uses it. A behavior that gives torques itself says that
its output is the safety controller. The [tutorial](../tutorials/a_device_in_torque.md) does this step by step.

Three ways to have a position controller, and where its gains are:

| The controller runs | The joint takes | Good when |
|---|---|---|
| in the firmware of the motor | `position` | the motor has one. It has the shortest delay |
| in ros2_control, above the safety controller | `effort` | the motor takes only torque, or you want to change the controller |
| in the behavior itself, such as `Guide` | `effort` | the pull is soft. It runs at the rate of the generator server, and not in the control loop |

## How fast each part runs

| Part | Rate | Where it is set |
|---|---|---|
| the control loop: driver, safety controller, controllers above it | 500 Hz in the demo | `update_rate` of the controller manager of the device |
| the generator server | 100 Hz | `rate` |
| the supervisor asks its tree | 50 Hz | |

Between two references a command keeps its value, and no change is faster than the velocity limit of the joint, or than its
`rate`. When a device is so stiff that you feel the 100 steps per second, raise the `rate` of the generator server.

## Read more

- [horus_generator_server](../configuration_and_development/packages/horus_generator_server.md): every rule of a movement, and of the controllers above the
  safety controller.
- [Write a Generator](../tutorials/a_new_generator.md).
- [A Device in Torque](../tutorials/a_device_in_torque.md).
