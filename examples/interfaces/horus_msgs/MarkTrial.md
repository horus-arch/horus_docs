Mark this moment of the trial that is recorded:

```bash
ros2 service call /horus/session/mark horus_msgs/srv/MarkTrial "{text: the knee hurts}"
```

```text
horus_msgs.srv.MarkTrial_Response(success=True, message='', mark=horus_msgs.msg.Mark(number=1, stamp=builtin_interfaces.msg.Time(sec=1797991838, nanosec=477363126), seconds=35.082, text='the knee hurts'))
```

The text can come later: send it with the `number` of the mark. From the console: `horus mark "the knee hurts"`.
