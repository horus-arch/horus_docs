# Write a Step

A protocol is made of steps. HORUS has four:

| Step | Does |
|---|---|
| `ExecuteBehavior` | moves a device |
| `AtPose` | asks whether the joints are at a pose |
| `Calibrate` | runs a calibration |
| `SendTrigger` | gives a pulse to other systems |

With them come the control nodes of BehaviorTree.CPP: `Sequence`, `Parallel`, `Repeat`, `RetryUntilSuccessful`, `Delay` and
[more](https://www.behaviortree.dev/docs/category/nodes-library). Together they are enough for most protocols. Write a step when a
protocol must **wait for something, or decide by something**, that none of them knows.

The example: the knee swings when the **person contracts a muscle**, not when the operator says so.

## 1. The step

```cpp title="src/wait_for_muscle.cpp"
--8<-- "tutorials/my_study/src/wait_for_muscle.cpp"
```

| Function | Is called | Rule |
|---|---|---|
| the constructor | when the protocol is loaded | check the settings here. A wrong one is then refused before anything moves |
| `providedPorts` | the same | names the attributes that the step has in the tree |
| `onStart` | when the step begins | forget what was before |
| `onRunning` | every 20 ms | **never wait.** Return `RUNNING`, and look again the next time |
| `onHalted` | when the protocol is stopped | end what the step began |

What HORUS gives to a step is in its `context`:

| | |
|---|---|
| `context->node()` | the ROS node, to subscribe and to call services |
| `context->problem = "..."` | why the step failed: the operator reads it |
| `context->warn("...")` | something went wrong, but the protocol goes on. It is in the trial |

A step that moves a device has an attribute `device`. That is how the supervisor knows which devices may move. Most of the
time it is easier to put an `ExecuteBehavior` after yours, as below.

## 2. The library

Steps are in a library of their own, with one definition more than usual:

```cmake title="CMakeLists.txt"
add_library(my_study_steps SHARED src/wait_for_muscle.cpp)
target_compile_definitions(my_study_steps PRIVATE BT_PLUGIN_EXPORT)
ament_target_dependencies(my_study_steps horus_bt human_msgs)
install(TARGETS my_study_steps DESTINATION lib)
```

The supervisor loads it by its name, without `lib` and `.so`:

```yaml title="setups/my_step.yaml"
--8<-- "tutorials/my_study/setups/my_step.yaml"
```

## 3. The protocol

```xml title="trees/my_step.xml"
--8<-- "tutorials/my_study/trees/my_step.xml"
```

## 4. Run it

```bash
ros2 launch horus_bringup setup.launch.py setup:=my_step
```

```bash
horus calibrate /human/emg mvc
```

```text
right_biceps_femoris: 0.219 mV
right_rectus_femoris: 0.197 mV
```

```bash
horus run MuscleSwings
```

```text
MuscleSwings runs. Ctrl-C stops it.
/home/you/horus_data/subjects/no_subject/trials/2026-12-31_20-50-46
MuscleSwings is done
```

When no contraction comes for 20 s, the protocol fails with the words of the step. The simulated muscle contracts by itself, so stop the sensor to
see it:

```bash
horus node /sensors/emg stop
```

```bash
horus run MuscleSwings
```

```text
horus: MuscleSwings failed: right_rectus_femoris was not contracted in time
```

And with an attribute that is missing it does not start at all:

```text
horus: WaitForMuscle needs muscle="..." and above="..."
```

## Step, behavior or script?

| What you want | Write |
|---|---|
| wait, ask, decide between movements | a step |
| a new movement, or one that follows a sensor while it moves | a [generator](a_new_generator.md) |
| conditions in random order, a loop in Python | a [script](a_study_from_python.md) |
