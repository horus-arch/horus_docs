Whether what is sent to the exoskeleton reaches it, while a protocol runs:

```bash
ros2 topic echo --once /devices/exo/safety_controller/state
```

```yaml
state: 1
reason: following the reference
```

`1` is `STATE_PASS`. In standby the state is `0`, `idle`.
