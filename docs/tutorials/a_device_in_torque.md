# A Device in Torque

A motor in **position** is stiff: it goes where the behavior says, whatever the person does. A motor in **torque** gives way when the person
pushes. That is what most studies with people want, and it needs more thought:

| | In position | In torque |
|---|---|---|
| who closes the loop | the motor | controllers on the computer |
| the weight of the leg | the motor carries it | somebody must calculate it |
| after a stop | the joint can keep its pose | **a joint with zero torque falls** |
| a wrong sign | goes the wrong way, slowly | pushes harder and harder the wrong way |

## 1. The chain

A behavior says where the joint should be. Three controllers, one above the other, make a torque of it:

```mermaid
flowchart LR
  behavior["behavior"] -- "position" --> pid["<b>pid_controller</b><br/>stiffness and damping"]
  pid -- "torque" --> gravity["<b>gravity_compensation</b><br/>+ the weight of the leg"]
  gravity -- "torque" --> safety["<b>safety_controller</b><br/>limits and stops"]
  safety --> motor["motor"]
```

The first is a stock controller of ros2_control. Every device in HORUS has the last one. Each is optional but the last: a
light joint needs no gravity compensation, and a behavior that calculates torques itself needs no PID.

## 2. The settings

The simulated exoskeleton has them for all six joints, in
[`torque_control.yaml`](https://github.com/horus-arch/horus/blob/main/horus_sim/config/torque_control.yaml). For one
joint they are:

```yaml
/**/safety_controller:
  ros__parameters:
    type: horus_control/SafetyController
    commands: [right_knee_sagittal/effort]
    right_knee_sagittal/effort: {on_idle: 0.0, on_stop: 0.0, rate: 1000.0}    # rate: the fastest change [Nm/s]

/**/gravity_compensation:
  ros__parameters:
    type: horus_control/GravityCompensation
    fallback_controllers: [safety_controller]
    joints: [right_knee_sagittal]

/**/pid_controller:
  ros__parameters:
    type: pid_controller/PidController
    fallback_controllers: [safety_controller]
    dof_names: [gravity_compensation/right_knee_sagittal]    # where its torque goes
    reference_and_state_dof_names: [right_knee_sagittal]     # what it reads
    command_interface: effort
    reference_and_state_interfaces: [position]
    gains:
      gravity_compensation/right_knee_sagittal: {p: 250.0, d: 15.0, antiwindup_strategy: none}
```

- `fallback_controllers` is needed at every controller above the safety controller. When one fails, the safety controller takes
  over, and stops.
- The weight comes from the `<inertial>` of each link in the description. For a device on a person that is the device **and** the leg.

The behaviors say which controllers they need, and to which one they give their values:

```yaml title="config/torque_behaviors.yaml"
--8<-- "tutorials/my_study/config/torque_behaviors.yaml"
```

`home` and `walk` did not change. They still give positions, and do not know that the joints are in torque.

## 3. The setup

`load` names the controllers that wait until a behavior needs them:

```yaml title="setups/my_torque.yaml"
--8<-- "tutorials/my_study/setups/my_torque.yaml"
```

```xml title="trees/my_torque.xml"
--8<-- "tutorials/my_study/trees/my_torque.xml"
```

## 4. Run it

This needs MuJoCo, because without physics a torque moves nothing:

```bash
ros2 launch horus_bringup setup.launch.py setup:=my_torque
```

```bash
horus run Walk
```

Now press the emergency stop in the middle of a walk, and look:

```bash
horus estop
```

```bash
horus device exo
```

```text
exo: stopped: emergency stop
  left_ankle_sagittal         -0.500 rad
  left_hip_sagittal            0.255 rad
  left_knee_sagittal          -0.000 rad
  right_ankle_sagittal        -0.500 rad
  right_hip_sagittal          -0.048 rad
  right_knee_sagittal          0.039 rad
```

**The legs fell.** `on_stop: 0.0` means exactly that. Decide what is right for your device: a brake, a stiffness in the
motor, or a mechanical stop. HORUS holds no leg by itself.

## 5. Help instead of lead

`help` is a pull towards the same curves: `level * (stiffness * distance - damping * speed)`. The person can walk differently, and feels
a soft hand. `level` is an input, so a protocol gives it, and the operator can change it while it runs:

```bash
horus reset
```

```bash
horus run Help
```

With the exoskeleton empty, as here, the hips go from -0.13 to 0.58 rad at a level of 0.8, and from -0.14 to 0.66 rad at 0.4. The curve goes
from -0.17 to 0.56.

!!! warning "Damping comes first"
    With a damping of 4 instead of 25 at the hips, and nobody in the exoskeleton, the hips swing from -0.35 to 0.75 rad at a level of
    0.4: to the edge of their range. A little farther, and the safety controller stops the device with `left its range`. Start with a
    low `level` and much damping.

## 6. Your own device

Answer `effort` when the wizard asks how the driver takes a command. It then asks for the stiffness and the damping of each joint, and
writes the PID and the behaviors:

```bash
horus new my_knee.urdf --into ~/horus_ws/src
```

```text
How the driver takes a command. In torque a joint gives way when the person pushes.
position or effort (torque) [position]: effort
  What a joint in torque gets when no behavior moves it. At 0 it is free, and a raised
  leg falls. With `keep` the last torque stays.
  while no behavior moves it [Nm] [0.0]:
  after a stop [Nm] [0.0]:
  How hard it goes to a position, and brakes. They depend on the motor and the leg, so
  there is no answer to take. Try them without a person, from low to high. Too low, and
  the weight of the leg keeps a joint from its pose: the behavior then fails.
  right_knee_sagittal: stiffness [Nm/rad]: 40
  right_knee_sagittal: damping [Nm s/rad]: 2
```

The driver then takes `effort` as its command. Before a person wears it:

1. The limit `effort` in the URDF very low. It holds whatever the controllers calculate.
2. One joint, free to move, and a small stiffness. Does it go **towards** the pose? With a wrong sign it runs away.
3. More stiffness, then damping, until it follows without shaking.
4. The emergency stop, with the joint raised.

A motor that closes a loop itself, with a position, a stiffness and a damping, is simpler: give it the three as commands, see
[Commands that are not joints](../your_device/limits.md#commands-that-are-not-joints). That loop is faster than any over a
network.
