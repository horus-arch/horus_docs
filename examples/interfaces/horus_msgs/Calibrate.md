Calibrate one muscle, while the subject contracts it as hard as possible:

```bash
ros2 action send_goal /human/emg/calibrate horus_msgs/action/Calibrate \
  "{calibration: mvc, unit: right_rectus_femoris}"
```

```text
message: ''
summary: 'right_rectus_femoris: 0.141 mV'
files:
- subjects/S02/calibrations/human/emg/mvc/right_rectus_femoris/2026-12-31_02-09-53-525.yaml

Goal finished with status: SUCCEEDED
```

Without `unit` it calibrates every muscle. Without a subject the result is used, and not saved. From the console: `horus calibrate /human/emg mvc --unit right_rectus_femoris`.
