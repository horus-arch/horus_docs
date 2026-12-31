What the behavior `manual` of the exoskeleton takes, while the protocol `Manual` runs:

```bash
ros2 topic echo --once --qos-durability transient_local --qos-reliability reliable \
  /devices/exo/generator_server/inputs
```

```yaml
behavior: manual
inputs:
- right_hip_sagittal/position
- right_knee_sagittal/position
- right_ankle_sagittal/position
- left_hip_sagittal/position
- left_knee_sagittal/position
- left_ankle_sagittal/position
targets:
- .nan
- .nan
- .nan
- .nan
- .nan
- .nan
```

The targets are `.nan` until somebody sets them, with [SetInputs](../srv/SetInputs.md).
