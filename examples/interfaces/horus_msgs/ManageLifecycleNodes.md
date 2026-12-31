Stop one node of the setup, the simulated insoles, as the switch on the screen `System` does:

```bash
ros2 service call /horus/lifecycle_manager/manage_nodes \
  horus_msgs/srv/ManageLifecycleNodes "{command: 3, node: /sensors/insoles}"
```

```text
horus_msgs.srv.ManageLifecycleNodes_Response(success=True, message='')
```

`3` is `RESET`: the node disconnects. Start it again with `0`, `STARTUP`. From the console: `horus node /sensors/insoles stop`.
