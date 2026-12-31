What the exoskeleton does, while the protocol `Manual` runs:

```bash
ros2 topic echo --once /devices/exo/generator_server/state
```

```yaml
state: 3
behavior: manual
reason: manual
behaviors:
- home
- sit
- walk
- manual
```

`3` is `STATE_MOVING`. In Python: `horus.device('exo').state`.
