Start a protocol as a program does that has no HORUS library. An operator must be there: this heartbeat, in a terminal of its own, is one. It counts after a second or two.

```bash
ros2 topic pub -r 4 /horus/supervisor/heartbeat std_msgs/msg/String "{data: terminal}"
```

```bash
ros2 service call /horus/supervisor/command horus_msgs/srv/SupervisorCommand \
  "{command: 0, protocol: Manual}"
```

```text
horus_msgs.srv.SupervisorCommand_Response(success=True, message='')
```

`0` is `COMMAND_START`. When the heartbeat ends while the device may move, HORUS stops it. Stop the protocol with `1`, `COMMAND_STOP`. `horus run Manual` does all of this.
