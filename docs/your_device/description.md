# 1. The Description

The description says what the device is: its parts, its joints, and how far, how fast and how hard each joint may go. ROS
calls this file a [URDF](https://docs.ros.org/en/jazzy/Tutorials/Intermediate/URDF/URDF-Main.html).

```xml title="my_knee.urdf"
--8<-- "tutorials/my_knee.urdf"
```

A CAD program can export one. HORUS needs little of it:

| Part | Must be there | Used for |
|---|---|---|
| `<joint>` with a type that moves | yes | everything |
| `<limit lower upper velocity effort>` | **yes, all four** | the safety controller keeps the joint inside, and does not start without them |
| `<axis>` | yes | drawing, and to check the sign |
| `<visual>` with meshes | no | the picture in RViz |
| `<inertial>` | only for gravity compensation | how heavy each part is |

## The limits are the most important lines

HORUS stops a device that leaves them. So write what is **safe for a person**, and not what the motor can do:

| Limit | Unit | Think of |
|---|---|---|
| `lower`, `upper` | rad | the mechanical stops, less a few degrees |
| `velocity` | rad/s | walking needs about 6 rad/s at the knee. Start with much less |
| `effort` | Nm | for the first trials a tenth of what the motor can do |

For a [subject](../concepts/the_person.md#how-far-the-joints-go) they can become narrower, and never wider.

## Which way is positive?

The same for every device in HORUS:

- **flexion is positive**, on both sides; at the ankle, toes up;
- **zero is standing upright**, with straight legs.

An encoder rarely agrees. That is no problem: the driver turns the sign and moves the zero, in one place, in step 3. Behaviors, limits and the data
of the person then fit without any other change.

!!! danger "Get this right before a person wears it"
    With the wrong sign the limits of the person are on the wrong side.

## Names

HORUS calls the joint `right_knee_sagittal`: the side, the joint and the plane. Your URDF can keep its own names, such as
`kneeR`. The wizard of the next step asks for the name in HORUS, and renames a copy.

| Joint | Name |
|---|---|
| right knee, bending | `right_knee_sagittal` |
| left hip, to the front | `left_hip_sagittal` |
| left hip, to the side | `left_hip_frontal` |
| right ankle | `right_ankle_sagittal` |

## Check it

```bash
check_urdf my_knee.urdf
```

```text
robot name is: my_knee
---------- Successfully Parsed XML ---------------
root Link: thigh has 1 child(ren)
    child(1):  shank
```

Next: [2. The package](package.md)
