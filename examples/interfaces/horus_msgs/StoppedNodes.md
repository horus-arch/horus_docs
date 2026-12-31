Which nodes the operator stopped, here the simulated insoles:

```bash
ros2 topic echo --once /horus/lifecycle_manager/stopped
```

```yaml
nodes:
- /sensors/insoles
```

The supervisor reads it, so that a sensor that was stopped on purpose is not a fault while nothing moves. See [ManageLifecycleNodes](../srv/ManageLifecycleNodes.md).
