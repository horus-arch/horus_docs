# 4. Limits and Stops

Every command goes through the **safety controller**. It keeps the joint inside the limits of the description, and it stops the
device when something is wrong. You decide one thing: **what the joint does then**.

```yaml title="config/controllers.yaml"
--8<-- "tutorials/my_knee/config/controllers.yaml"
```

## What the joint does after a stop

`on_stop` is `keep` or a number:

| `on_stop` | A joint in position | A joint in torque |
|---|---|---|
| `keep` | keeps its pose, with the force of the motor | goes on pushing with the last torque. Rarely what you want |
| `0.0` | goes to 0 rad, as fast as its limit allows | is free: a raised leg falls |

There is no answer that is right for every device. Think of a person who stands on the leg when it happens, and of one who sits.

`on_idle` is the same for the time in which nothing is wrong and no behavior moves the joint. Without it, it is as `on_stop`.

Something that should happen only after a stop, such as a slow movement to a chair, is a [recovery](protocol.md) and not a
line here.

## What stops the device

The description gives the range, the speed and the torque. How far beyond them is still normal is in the same file as
`on_stop`. These are the defaults:

| It stops when | Setting | Default |
|---|---|---|
| the joint is outside its range by more than | `range_tolerance` | 0.05 rad |
| it is faster than its limit by more than | `speed_tolerance` | 0.5, so 150 % of it |
| its torque is above its limit by more than | `effort_tolerance` | 0.1, so 110 % of it |
| ... for longer than | `effort_timeout` | 0.05 s |
| the position of a joint is not a number for | `position_timeout` | 0.05 s |
| the behavior sends nothing for | `reference_timeout` | 0.1 s |

A noisy torque sensor may need a larger `effort_tolerance`. All settings are on the page of
[horus_control](../configuration_and_development/packages/horus_control.md).

## Commands that are not joints

A stimulation channel, a stiffness, a valve: each is one more line, with its own range because the description has none:

```yaml
commands: [right_knee_sagittal/position, right_knee_sagittal/stiffness, right_quadriceps/current]
right_knee_sagittal/position: {on_stop: keep}
right_knee_sagittal/stiffness: {min: 0.0, max: 60.0, on_stop: 20.0}
right_quadriceps/current: {min: 0.0, max: 0.06, on_stop: 0.0}
```

## How far the joint of this person goes

The device bends to 1.9 rad. The person in it perhaps does not. HORUS never goes beyond the device, and narrows it for the subject:

| Source | How |
|---|---|
| the normal range of a healthy adult | nothing to do. It counts until there is one of the next two |
| typed by you | `horus subject S01 --limit right_knee_sagittal=0:60`, in degrees |
| measured with the device | the calibration `knee_range` of [step 6](sensors.md) |

When a joint has both a typed and a measured limit, the narrower one counts.

!!! warning "Keep `home` inside the range"
    A joint does not go beyond the limit of the subject, so `Home` cannot arrive when `home` lies outside. It then fails with
    `home: right_knee_sagittal did not arrive: it is at 0.200 rad and should be at 0.000 rad`.

## Check it

Start the motor and the setup as in [step 3](driver.md#check-it), bend the knee, and press the emergency stop:

```bash
horus actuators my_knee on
```

```bash
horus move my_knee bend
```

```bash
horus estop
```

```bash
horus device my_knee
```

```text
my_knee: stopped: emergency stop
  right_knee_sagittal          1.000 rad
```

It keeps its pose. Nothing moves now, whatever you start. Release it:

```bash
horus reset
```

Now try the other one. Write `{on_stop: 0.0, on_idle: keep}`, build, start again, and do the same: the knee goes straight when you press the
emergency stop. Without the `on_idle: keep` it would go straight after every behavior too. Put back what is right for **your** device.

??? note "Where does `bend` come from?"
    It is a behavior of the next step. With the package as the wizard made it, use `manual` on the page to bend the knee.

Next: [5. Behaviors](behaviors.md)
