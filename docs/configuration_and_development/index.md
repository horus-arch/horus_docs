# Configuration & Development

The reference: what every part does, its settings and its interfaces. To do one thing step by step, see the
[tutorials](../tutorials/index.md).

<div class="grid cards" markdown>

-   :octicons-law-24: **[The contract of a device](contract.md)**

    What a device must do to work with HORUS, and what HORUS does with it.

-   :octicons-package-24: **[Packages](packages/index.md)**

    One page for each: how it works, its topics, its parameters.

-   :octicons-comment-discussion-24: **[Interfaces](interfaces/index.md)**

    Every message, service and action, with an example that ran.

-   :octicons-code-24: **[C++ API](api.md)**

    Every class and function.

</div>

## Where a setting is

| What you want to change | Where |
|---|---|
| which devices, sensors and protocols run | the file of the setup, see [horus_bringup](packages/horus_bringup.md) |
| the limits of a joint, its zero, its names | the URDF of the device |
| what a joint does between behaviors and after a stop | the settings of the [safety controller](packages/horus_control.md), in the package of the device |
| how a device walks, its poses | `behaviors.yaml` of the device, see [horus_generators](packages/horus_generators.md) |
| the order of a trial, and what follows a failure | the behavior tree, see [horus_bt](packages/horus_bt.md) |
| a sensor: its rate, its address, its channels | the file of its driver. HORUS only passes it on |
| anything of a node of HORUS, for one setup | `settings` in the file of the setup |
| the body and the straps of one person | `subject.yaml`, see [horus_human_description](packages/horus_human_description.md) |

## Your things and HORUS

What is yours is in a package next to HORUS, and nothing in HORUS changes. Each part of HORUS loads its own file from there, by the
name that the setup gives:

```mermaid
flowchart LR
  subgraph yours["Your package"]
    setups["<b>setups/</b><br/>what runs"]
    trees["<b>trees/</b><br/>the protocols"]
    behaviors["<b>config/</b><br/>the movements, the limits"]
    urdf["<b>urdf/</b><br/>the joints, the driver"]
  end
  subgraph horus["HORUS"]
    launcher["launcher"]
    supervisor["supervisor"]
    server["generator server"]
    control["control loop"]
  end
  setups --> launcher
  trees --> supervisor
  behaviors --> server
  behaviors --> control
  urdf --> control
```

Only something really new needs code: one C++ file in `src/` or `plugins/` of your package, which HORUS loads by its name. `horus new`
makes such a package from a URDF: see [Set Up Your Device](../your_device/index.md).

## Where new code goes

Most things need no code. Start at the top, and stop at the first that fits:

| You want | You write | Example |
|---|---|---|
| another pose, or another speed of a movement | settings of a generator that exists | `sit` |
| another order of steps | a behavior tree in XML | [`Walk`](../tutorials/a_new_protocol.md) |
| a loop with your own logic, or with a sensor, up to about 50 Hz | a Python program | [a study](../tutorials/a_study_from_python.md) |
| a new movement, a learned policy too | a [generator](packages/horus_generator_core.md), a C++ plugin | [Swing](../tutorials/a_new_generator.md) |
| a control law in every cycle of the hardware | a controller of ros2_control above the safety controller | the gravity compensation of [horus_control](packages/horus_control.md) |
| a value that is found for a subject | a [calibration](../tutorials/a_new_calibration.md), a C++ plugin | `EmgMvc` |
| another way to calculate the joint angles or the place of the body | a method of [horus_estimators](packages/horus_estimators.md), a C++ plugin | [a method of your own](../tutorials/a_joint_angle_method.md) |
| something about the person from calibrated data, such as events of the gait | a node of your own, listed under `human` in the setup | |
| another kind of step in a protocol | a [leaf](../tutorials/a_new_step.md), a C++ plugin | `AtPose` |

A **generator** gives a reference 100 times per second, may be slow once in a while, and is stopped when it goes silent. A
**controller** runs inside the control loop, 500 times per second, where a late answer is a fault. When you can choose, take
the generator.

## The rules

They hold for every package of the core, and are in
[CONTRIBUTING.md](https://github.com/horus-arch/horus/blob/main/CONTRIBUTING.md) with the style of the code:

1. The core names no device, no sensor and no maker.
2. Every command passes through the safety controller.
3. A device moves only when the mode allows it, and only when the protocol names it.
4. Joints have names, never a place in a list.
5. Hard deadlines exist only inside ros2_control.
6. Standard messages and controllers of ROS are used where they exist.
7. Everything works from Python and the console. Nothing needs the page.
