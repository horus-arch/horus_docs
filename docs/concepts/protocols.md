# Protocols

A protocol is what the operator starts: the steps of an experiment, in order. This page explains behavior trees for somebody
who never used one, and then what HORUS adds to them.

## Why a tree

A list of steps is not enough for a device on a person. Something fails: the leg does not arrive, a calibration has no
result. A script then needs an `if` after every line. A **behavior tree** has the answer in its shape: each step says one of
three things, and the node above it decides what follows.

| A step says | Meaning |
|---|---|
| `SUCCESS` | it is done |
| `FAILURE` | it could not do it, and says why |
| `RUNNING` | it is still busy: ask again |

HORUS asks the tree every 20 ms. It uses [BehaviorTree.CPP](https://www.behaviortree.dev/docs/intro), so everything
that is written about it holds here.

## An example

This is the protocol `Walk` of the demo:

```xml
<BehaviorTree ID="Walk">
  <Sequence>
    <ExecuteBehavior behavior="home"/>
    <AtPose pose="right_knee_sagittal=0.1 left_knee_sagittal=0.1" tolerance="0.05"/>
    <ExecuteBehavior behavior="walk" duration="10"/>
    <ExecuteBehavior behavior="home"/>
  </Sequence>
</BehaviorTree>
```

```mermaid
flowchart TB
  s["Sequence<br/>one after the other, until one fails"] --> a["ExecuteBehavior<br/>home"]
  s --> b["AtPose<br/>are the knees at home?"]
  s --> c["ExecuteBehavior<br/>walk, 10 s"]
  s --> d["ExecuteBehavior<br/>home"]
```

A `Sequence` runs its children from top to bottom. When all said `SUCCESS`, it does too. When one says `FAILURE`, it stops
there: a knee that is not at home means no walk.

## The nodes that hold others

These come with BehaviorTree.CPP. Four are enough for most protocols:

| Node | What it does | Use it for |
|---|---|---|
| `Sequence` | one child after the other; fails with the first that fails | the steps of a trial |
| `Fallback` | tries one child after the other; succeeds with the first that succeeds | "if this does not work, do that" |
| `Parallel` | runs its children at the same time | two devices together, or a calibration while a joint moves |
| `RetryUntilSuccessful` | repeats its child until it succeeds, at most `num_attempts` times | going home after a failure |

## The steps of HORUS

| Step | What it does |
|---|---|
| `ExecuteBehavior` | runs a behavior of a device: how fast, how long, with which inputs |
| `AtPose` | checks that the joints are at a pose. It moves nothing |
| `Calibrate` | runs a calibration of a node, as the button on the page does |
| `SendTrigger` | sends a pulse to other systems that record, so that their recordings can be lined up |

All their settings are on the page of [horus_bt](../configuration_and_development/packages/horus_bt.md). You can add
[a step of your own](../tutorials/a_new_step.md).

`duration` asks a behavior to **finish**, and waits: a walk completes its stride. A behavior that ends by itself, such as
`home`, needs none.

## What the setup says about a protocol

A tree is only a file. The setup says which trees the operator can start, and what belongs to each:

```yaml
protocols:
  files: [trees/study.xml]
  start:
    - Home: {record: false}
    - Walk: {recovery: Recovery, needs: [/human/emg/mvc]}
```

| Key | Meaning |
|---|---|
| `recovery` | a tree that runs by itself when this one failed. Without one the devices stay where they are |
| `needs` | calibrations that must have a result for the subject. Without them the start is refused, with what is missing |
| `record: false` | it leaves no trial. Use it for what is not data, such as going home |

## When a step fails

```mermaid
flowchart LR
  f["a step fails"] --> q{"has the protocol<br/>a recovery?"}
  q -->|yes| r["RECOVERY<br/>the recovery runs"]
  q -->|no| s["STANDBY<br/>the devices stay where they are"]
  r -->|works| s
  r -->|fails too| e["EMERGENCY_STOP"]
```

**A failure is not a fault.** A failure is a step that did not reach its goal: the protocol handles it. A fault is a part that is
broken, such as a driver without its device: that is always an emergency stop, and no tree runs then.

## Which devices move

A step names its device: `device="my_exo"`. With one device in the setup it can be left out. HORUS reads the tree before it
starts, and only the devices that its steps name may move while it runs. Another device in the same setup refuses every command.

## Protocol, program or behavior

| Use | When | Start it with |
|---|---|---|
| a behavior alone | to try a movement | `horus move exo walk --duration 5` |
| a **protocol** | the steps are always the same, and somebody else runs them | `horus run Walk` |
| a **program**, in Python | the next step depends on data, or conditions are in a random order | [your script](../tutorials/a_study_from_python.md) |

All three obey the same modes and the same limits, and all three are recorded.

## Read more

- [Write a Protocol](../tutorials/a_new_protocol.md), step by step.
- [horus_bt](../configuration_and_development/packages/horus_bt.md): every step and its settings.
- [BehaviorTree.CPP](https://www.behaviortree.dev/docs/learn-the-basics/BT_basics): the basics, with more examples.
