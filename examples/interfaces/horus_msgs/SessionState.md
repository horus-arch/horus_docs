What is recorded now:

```bash
ros2 topic echo --once /horus/session/state
```

```yaml
subject: S02
trial: 2026-12-31_19-37-25
protocol: Manual
recording: true
folder: /home/you/horus_data/subjects/S02/trials/2026-12-31_19-37-25
outcome: ''
problem: ''
marks:
- number: 1
  stamp:
    sec: 1798400255
    nanosec: 123861140
  seconds: 9.875
  text: the knee hurts
```

`outcome` is empty while the trial is recorded, and `recording` says that the recorder writes it now.

`sensors`, left out here, lists the drivers of the setup with their buttons. `horus sensor` prints them.
