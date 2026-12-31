Which calibrations the EMG node has, and which of them it uses:

```bash
ros2 topic echo --once /horus/calibrations \
  --filter "m.node == '/human/emg'"
```

```yaml
node: /human/emg
subject: S02
names:
- mvc
calibrations:
- calibration: mvc
  unit: right_rectus_femoris
  calibrated: true
  file: subjects/S02/calibrations/human/emg/mvc/right_rectus_femoris/2026-12-31_19-35-47-981.yaml
  limits: false
  applied: true
  until_done: false
  fields: []
  values: []
```

One entry for each calibration and muscle, of which the first is shown. `calibrated` turns `true`, and `file` gets a name, after a [Calibrate](../action/Calibrate.md). With `limits`, the result also limits the device, and `applied` says whether its safety controller has it. From the console: `horus calibrate`.
