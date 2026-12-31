# Write a Joint Angle Method

HORUS calculates the joint angles of the person from the inertial sensors on the body. **How** is a method, a plugin that the setup
names. So you can try your own, compare it with the usual one, and change nothing else.

```mermaid
flowchart LR
  imus["/human/imus<br/>calibrated sensors"] --> node["/human/joint_angles"]
  model["/human/model<br/>the body of the subject"] --> node
  method["<b>your method</b>"] -.-> node
  node --> angles["/human/joint_states"]
```

The usual one, `SegmentDifference`, takes the difference between the orientations of two neighbouring segments. It needs a correct
**heading** of every sensor: where it points, seen from above. In a building with iron in the floor the heading is often wrong.

The example does without it. It takes the two segments of a joint as facing the same way, and uses only how they lean, which comes from
gravity. The price: it cannot see a leg that turns about its long axis.

## 1. The class

It derives from {{ api('horus_estimators::JointAnglesMethod') }}:

```cpp title="src/same_heading.cpp"
--8<-- "tutorials/my_study/src/same_heading.cpp"
```

| Function | Gets | Gives |
|---|---|---|
| `configure` | the node, for settings and more topics | |
| `body` | the joints of this subject: which two segments, and the signs of the three hinges | |
| `estimate` | the sensors at one moment, each with the name of its segment | three angles for each joint, or nothing for one that it cannot measure |

- **Give nothing rather than a wrong angle.** A joint without an angle is not in the message, and everybody sees it.
- The three angles are sagittal, frontal, transverse, in rad.
- A method that needs more than inertial sensors, such as a neural network with EMG, subscribes to it in `configure`.

## 2. Test it without a robot

A method has no robot and no topics in it, so a test needs neither. This one bends a knee by 1 rad, and turns the heading of the lower sensor
by 0.3 rad:

```cpp title="test/test_same_heading.cpp"
--8<-- "tutorials/my_study/test/test_same_heading.cpp"
```

```bash
colcon test --packages-select my_study --event-handlers console_direct+
```

```text
1: SegmentDifference: 0.978888 -0.167647 0.249966
...
1: [  PASSED  ] 2 tests.
```

The usual method sees 10° to the side and 14° of turning that are not there. Ours says 1, 0, 0.

## 3. The setup

The plugin is exported as in [Write a Calibration](a_new_calibration.md#2-the-plugin), but to `horus_estimators`. Then one line
chooses it:

```yaml title="setups/my_angles.yaml"
--8<-- "tutorials/my_study/setups/my_angles.yaml"
```

## 4. Compare it with the device

In the demo the person moves exactly as the exoskeleton, so the right answer is known. Take the pose, walk, and compare:

```bash
ros2 launch horus_bringup setup.launch.py setup:=my_angles
```

```bash
horus subject S01 --create --measure height=1.75 --measure mass=70
```

```bash
horus calibrate /human/imus pose
```

```bash
horus run Walk
```

```bash
python3 knee.py $(ls -d ~/horus_data/subjects/S01/trials/* | tail -1)
```

```text
1807 angles, 0.00 degrees apart, at most 0.50
```

The numbers differ a little from run to run. `knee.py` is the script of [Record and Read a Trial](a_trial.md).

## Where the body is

Which way the pelvis tilts and where it is in the room is another plugin of the same package, a `BodyPoseMethod`. See
[horus_estimators](../configuration_and_development/packages/horus_estimators.md).
