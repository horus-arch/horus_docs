The subjects of a setup, before it is started. The launcher answers (`horus.launch.py`):

```bash
ros2 service call /horus/launcher/list_subjects horus_msgs/srv/ListSubjects \
  "{setup: demo}"
```

```text
horus_msgs.srv.ListSubjects_Response(subjects=[], selected='', message='')
```

Here there are none yet. While a setup runs, `/horus/session/list_subjects` gives its subjects. From the console: `horus subject`.
