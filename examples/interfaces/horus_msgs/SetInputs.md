Move the right knee of the exoskeleton by hand to 0.8 rad within 2 s, while the protocol `Manual` runs:

```bash
ros2 service call /devices/exo/generator_server/set_inputs horus_msgs/srv/SetInputs \
  "{inputs: [right_knee_sagittal/position], values: [0.8], duration: 2.0}"
```

```text
horus_msgs.srv.SetInputs_Response(success=True, message='')
```

The names come from [BehaviorInputs](../msg/BehaviorInputs.md).
