# Write a Protocol

A protocol is a behavior tree: the steps of a trial, in order, and what follows when one fails. It is an XML file of
[BehaviorTree.CPP](https://www.behaviortree.dev/docs/intro), so no code is compiled.

## 1. The tree

```xml title="trees/study.xml"
--8<-- "tutorials/my_study/trees/study.xml"
```

`ExecuteBehavior` moves a device: a behavior, how fast, for how long, and with which inputs. `AtPose` fails when the joints
are not where they should be, so the walk starts only from home. All steps are on the page of
[horus_bt](../configuration_and_development/packages/horus_bt.md), and the control nodes, such as `Sequence`, `Parallel` and
`RetryUntilSuccessful`, are those of BehaviorTree.CPP.

With several devices a step says which one it moves, `device="arm"`, and the others stay where they are. See
[Two Devices](two_devices.md).

## 2. The setup

```yaml
protocols:
  files: [trees/study.xml]
  start:
    - MyTrial: {recovery: BackHome, needs: [/human/emg/mvc]}
```

- `start` lists what the operator can start. `BackHome` is not in it: it only runs after `MyTrial` failed.
- `needs` names calibrations. Without them the protocol is refused, with the reason.
- A protocol that is no data, such as going home, can say `record: false`: `- Home: {record: false}`. It then leaves no trial.

## 3. Run it

```bash
ros2 launch horus_bringup setup.launch.py setup:=my_study
```

```bash
horus run MyTrial
```

```text
horus: not calibrated: /human/emg mvc right_rectus_femoris, right_biceps_femoris
```

So calibrate first. The subject contracts each muscle as hard as possible:

```bash
horus calibrate /human/emg mvc
```

```text
right_biceps_femoris: 0.217 mV
right_rectus_femoris: 0.226 mV
```

```bash
horus run MyTrial
```

```text
MyTrial runs. Ctrl-C stops it.
/home/you/horus_data/subjects/no_subject/trials/2026-12-31_02-52-33
MyTrial is done
```

## What may go wrong

| What happens | What follows |
|---|---|
| a step fails | the recovery runs. Without one the devices stay where they are, and the mode is `STANDBY` |
| the operator stops it | the devices stay where they are |
| the emergency stop, a fault, or the operator is gone | `EMERGENCY_STOP`: nothing moves until the reset, and the protocol starts again from its beginning |

A tree that names a behavior or a device that does not exist is refused before it starts, and the others still work.

## Trees that you may need

A protocol that zeroes a load cell itself, before it walks:

```xml
<Sequence>
  <ExecuteBehavior behavior="home"/>
  <Calibrate node="/devices/exo/calibration" calibration="load_zero"/>
  <ExecuteBehavior behavior="walk" duration="10"/>
</Sequence>
```

A walk at three speeds, with a mark in the recording that other systems see too (see [Send a Trigger](a_trigger.md)):

```xml
<Sequence>
  <ExecuteBehavior behavior="home"/>
  <SendTrigger/>
  <ExecuteBehavior behavior="walk" duration="30" speed="0.5"/>
  <ExecuteBehavior behavior="walk" duration="30" speed="0.75"/>
  <ExecuteBehavior behavior="walk" duration="30" speed="1.0"/>
  <ExecuteBehavior behavior="home"/>
</Sequence>
```

A collection that lasts as long as a movement, both at the same time:

```xml
<Parallel success_count="1" failure_count="1">
  <Calibrate node="/devices/exo/calibration" calibration="knee_range"/>
  <ExecuteBehavior behavior="manual"/>
</Parallel>
```

## Next

- [Write a Step](a_new_step.md), when none of the steps does what you need.
- [Protocols](../concepts/protocols.md): what a behavior tree is, and why.
