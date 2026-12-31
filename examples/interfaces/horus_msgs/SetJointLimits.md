Write how far the right knee of the selected subject goes. Each side counts only when it is marked as given:

```bash
ros2 service call /human/model/set_joint_limits horus_msgs/srv/SetJointLimits \
  "{limits: [{joint: right_knee_sagittal, min: 0.0, max: 1.6, min_given: true, max_given: true}]}"
```

```text
horus_msgs.srv.SetJointLimits_Response(success=True, message='')
```

`horus subject --limits` then shows that both sides are of the subject. The values are in degrees there:

```text
right_knee_sagittal                0.0 subject       91.7 subject
left_knee_sagittal                -1.0 normal       137.7 normal
```

From the console: `horus subject --limit right_knee_sagittal=0:92`.
