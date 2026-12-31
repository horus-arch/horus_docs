The mode of HORUS, and what can be started:

```bash
ros2 topic echo --once /horus/supervisor/state
```

```yaml
mode: 1
may_move: []
cause: 6
reason: ready
operator_connected: true
waiting: []
warnings: []
protocols:
- Home
- Walk
- ZeroAndWalk
- KneeRange
- Manual
```

`1` is `MODE_STANDBY`. The other fields are left out here. For people, `horus status` says the same.
