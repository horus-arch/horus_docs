Make a subject, and select it for the next trials:

```bash
ros2 service call /horus/session/select_subject horus_msgs/srv/SelectSubject \
  "{subject: S02, create: true}"
```

```text
horus_msgs.srv.SelectSubject_Response(success=True, message='')
```

Without `create`, an unknown subject is refused. From the console: `horus subject S02 --create`.
