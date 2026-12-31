Which setups can be started, and which one runs. The launcher says it (`horus.launch.py`):

```bash
ros2 topic echo --once /horus/launcher/state
```

```yaml
setups:
- demo
- demo_sim
status: 2
setup: demo
message: ''
```

`2` is `STATUS_RUNNING`. From the console: `horus setup`.
