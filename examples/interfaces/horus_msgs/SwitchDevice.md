Start again what is not active of a device, as the supervisor does in a reset:

```bash
ros2 service call /devices/arm/generator_server/switch_device horus_msgs/srv/SwitchDevice \
  "{command: 2}"
```

```text
horus_msgs.srv.SwitchDevice_Response(success=True, message='', changed=False)
```

Everything was active, so nothing `changed`. This service is for the supervisor. An operator or a program switches a device with [SupervisorCommand](SupervisorCommand.md), which knows whether it is allowed now, or with `horus device arm off` and `horus actuators arm off`.
