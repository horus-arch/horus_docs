Start a setup for a new subject. The launcher does it (`horus.launch.py`):

```bash
ros2 service call /horus/launcher/start horus_msgs/srv/StartSetup \
  "{setup: demo, subject: S01, create: true}"
```

```text
horus_msgs.srv.StartSetup_Response(success=True, message='')
```

It is refused while another setup runs. `/horus/launcher/stop` (`std_srvs/Trigger`) stops it. From the console: `horus setup demo --subject S01 --create`.
