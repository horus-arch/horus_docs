Use a saved result again, by its name in [ListCalibrations](ListCalibrations.md):

```bash
ros2 service call /human/emg/load_calibration horus_msgs/srv/LoadCalibration \
  "{unit: right_rectus_femoris, file: subjects/S02/calibrations/human/emg/mvc/right_rectus_femoris/2026-12-31_02-09-53-525.yaml}"
```

```text
horus_msgs.srv.LoadCalibration_Response(success=True, message='')
```

It stays in use until a new calibration of that muscle.
