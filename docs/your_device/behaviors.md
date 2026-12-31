# 5. Behaviors

A behavior is a movement with a name. You write it as settings, and one of the **generators** of HORUS calculates it:

| Generator | Moves | Ends |
|---|---|---|
| `Waypoints` | through points, one after the other | at the last one |
| `Pattern` | along a curve that repeats: walking, cycling, curls | after `cycles`, or never |
| `Guide` | as Pattern, but with a soft torque towards the curve | as Pattern |
| `Manual` | where the operator puts the slider | when it is ended |

The knee has four behaviors:

```yaml title="config/behaviors.yaml"
--8<-- "tutorials/my_knee/config/behaviors.yaml"
```

- **`home`** has one point. It starts from wherever the joint is, smoothly.
- **`bend`** has two points, 0.6 rad after 1.5 s and 1.0 rad after 3 s.
- **`curl`** repeats a curve of ten values, at equal distances in time. The last one joins the first.
- **`manual`** needs nothing but the name of the command.

`arrive_tolerance` makes `home` and `bend` say whether the joint arrived. Without it they end after their time, wherever the joint
is. How exact it can be depends on your motor and its gains.

!!! note "Faster than the joint may go?"
    The safety controller holds the command at the velocity limit, 3 rad/s here. The joint then falls behind the curve. Look at
    it on the page, and give `curl` a longer `period`.

## Inputs

An input is a value that you give when the behavior starts, or change while it runs. `Pattern` has `cycles`, how
often it repeats. A protocol gives it with `inputs`, and the console with `--input`, as below.

## Check it

Build the package, and start the motor and the setup as in [step 3](driver.md#check-it). After every start the actuators are off:

```bash
horus actuators my_knee on
```

```bash
horus move my_knee bend
```

```bash
ros2 topic echo --once --field position /devices/my_knee/joint_states
```

```text
array('d', [1.0000000116728047])
---
```

Now two bends instead of five, at 80 % of the speed:

```bash
horus move my_knee curl --input cycles=2 --speed 0.8
```

For a movement that no generator can make, [write a generator](../tutorials/a_new_generator.md): one C++ class.

Next: [6. Sensors](sensors.md)
