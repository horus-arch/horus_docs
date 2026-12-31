# Modes and Safety

One question matters more than all others: **may this device move now?** This page says who answers it, what stops a device, and
what its joints do then.

!!! warning "HORUS is not a certified safety function"
    What is described here is software on a computer that can fail. A device that a person wears needs a firmware that makes it
    safe by itself, and a physical button that cuts its power.

## The modes

The supervisor has one mode for everything: for all devices, because one person wears them.

```mermaid
stateDiagram-v2
  [*] --> INIT
  INIT --> STANDBY: nothing is missing
  STANDBY --> RUN: start a protocol or a program
  RUN --> STANDBY: it is done, or stopped,<br/>or it failed without a recovery
  RUN --> RECOVERY: it failed, and has a recovery
  RECOVERY --> STANDBY: it is done, or stopped
  STANDBY --> EMERGENCY_STOP
  RUN --> EMERGENCY_STOP: the button, a fault,<br/>or the operator is lost
  RECOVERY --> EMERGENCY_STOP: also when it fails
  EMERGENCY_STOP --> INIT: reset
```

| Mode | What it means | What you do in it |
|---|---|---|
| `INIT` | something is still missing. `horus status` lists it under `waits for` | wait, or start what is missing |
| `STANDBY` | ready. Nothing may move | choose the subject, calibrate, switch the actuators on |
| `RUN` | a protocol or a program moves the devices that it names | watch, mark, stop |
| `RECOVERY` | the protocol failed, and its recovery brings the device back by itself | watch, stop |
| `EMERGENCY_STOP` | something is wrong. Nothing moves until somebody resets | look at the reason, repair it, reset |

A device moves in two of them, `RUN` and `RECOVERY`, and only when the protocol names it. Moving a joint by hand is no
mode of its own: it is a protocol like any other, whose behavior takes values while it runs.

## Ways to end a run

| You say | What happens | Then |
|---|---|---|
| `horus finish` | the behavior that runs ends well: a walk completes its cycle first | the protocol goes on with its next step |
| `horus stop`, or Ctrl+C in `horus run` | the behavior ends at once, and the protocol with it | `STANDBY`: start again when you like |
| `horus estop`, or the red button of the page | every device stops, in the next cycle of its control loop | `EMERGENCY_STOP`: nothing starts before a reset |

A protocol is never continued after a stop. It starts again from its beginning.

## What stops a device

Three things can stop it, and none of them needs the others:

```mermaid
flowchart LR
  subgraph one["1. Safety controller, in the control loop"]
    a["emergency stop<br/>a joint out of its range, too fast,<br/>or with too much torque<br/>a behavior or the supervisor is silent"]
  end
  subgraph two["2. Supervisor"]
    b["a device, or a critical sensor fails<br/>the operator is gone<br/>a recovery fails"]
  end
  subgraph three["3. Device"]
    c["the link or the computer fails"]
  end
  one --> stop(["stop"])
  two --> stop
  three --> safe(["safe by itself"])
```

**The safety controller** runs inside the control loop, so it is the fastest. These are its times and tolerances, when the
settings of a device say nothing else:

| It stops the device when | After |
|---|---|
| the emergency stop is pressed | the next cycle |
| the running behavior sends nothing any more | 0.1 s (`reference_timeout`) |
| the supervisor sends nothing any more | 0.5 s (`supervisor_timeout`) |
| a joint is beyond its range by more than 0.05 rad | the next cycle (`range_tolerance`) |
| a joint is more than half faster than its velocity limit | the mean over 0.05 s (`speed_tolerance`) |
| the measured torque is more than a tenth above its limit | 0.05 s (`effort_tolerance`, `effort_timeout`) |
| the position of a joint is not known | 0.05 s (`position_timeout`) |

**The supervisor** knows more, and is slower. A fault of a critical part is an emergency stop: its safety controller, its
generator server, and every sensor or node that the setup lists in `critical`. Any other sensor that is lost is a warning, and
the run goes on. The operator counts too: a console, a page or a program that started a protocol says four times per second that it is there. When that
ends while a device may move, everything stops.

**The device** is the last one. When the link or the computer fails, only its firmware can act. The
[contract](../configuration_and_development/contract.md) says what HORUS expects of it.

## What a joint does then

A safety controller that stops can do one of two things with each command, and **you** choose it in the settings of the
device:

| Value | What the command does | Think of |
|---|---|---|
| `keep` | it keeps its value. For a position: the joint keeps its pose | a joint that is commanded in position |
| a number | it gets that number, at once | a torque of `0.0`: the joint is free. A stimulation of `0.0`: it ends |

There are two moments, and so two settings: `on_stop` is what a command does after a stop, and `on_idle` what it does while
nothing is wrong and no behavior runs. `on_stop` has no default, because no value is right for every device.

```yaml
right_knee_sagittal/position: {on_stop: keep}                   # a joint in position keeps its pose
right_biceps_brachii/current: {on_stop: 0.0, min: 0.0, max: 0.06}    # a stimulation ends
```

!!! danger "A joint in torque with 0.0 lets the leg fall"
    HORUS has no spring and no brake of its own. A device in torque that must carry the leg after a stop does it with its
    own gains, as commands with a number here, with a mechanical brake, or in its driver.

## Limits

A joint can never be asked for more than the smallest of these:

| Limit | Where it is | Who sets it |
|---|---|---|
| of the device | `<limit>` of the joint in the URDF: range, velocity, torque | who builds the device |
| of a setup | `min` and `max` of a command, in the settings of the safety controller | who writes the setup |
| of the subject | measured with a calibration, typed by the operator, or else the normal range of a healthy adult | [the person](the_person.md) |

A reference beyond a limit is not an error: the joint goes to the limit and stays there. A joint that is **measured** beyond it is one, and
stops the device.

**A device waits for the limits of the subject.** As long as the safety controller has not taken a limit that was saved for the
subject, every start is refused. A limit that was never measured is a warning: you decide.

## The actuators

A device can be connected with its actuators off. It then measures and can be calibrated, and nothing moves it. This is the
usual state after a setup has started: somebody switches the actuators on when the person is ready.

```bash
horus actuators exo on
```

| Setting of the device | Default | Meaning |
|---|---|---|
| `power_at_start` | `false` | the actuators are on when the setup has started |
| `off_after_stop` | `never` | the actuators go off this long after a stop [s] |

- In an emergency stop the actuators can be switched off, and on again only after the reset.
- **A reset gives no power.** Actuators that were off stay off.

## The reset

1. Read the reason: `horus status`, or the bar of the page.
2. Repair it. A fault that is still there refuses the reset, and so does an emergency stop that is still pressed.
3. Reset:

    ```bash
    horus reset
    ```

A device that failed is started again by it: its driver is activated once more, which clears the fault. When that does not
work, the answer says why, and you can try again. One thing a reset cannot do is to bring back a driver whose program crashed: then start the setup
again.

## Read more

- [horus_control](../configuration_and_development/packages/horus_control.md): every rule and every setting of the safety controller.
- [horus_supervisor](../configuration_and_development/packages/horus_supervisor.md): every reason for a refusal, and what a fault is.
- [Limits and Stops](../your_device/limits.md): to set all of this for a device of your own.
