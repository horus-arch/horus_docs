The saved results of one muscle, for the selected subject:

```bash
ros2 service call /human/emg/list_calibrations horus_msgs/srv/ListCalibrations \
  "{unit: right_rectus_femoris}"
```

```text
horus_msgs.srv.ListCalibrations_Response(files=['subjects/S20/calibrations/human/emg/mvc/right_rectus_femoris/2026-12-31_22-39-10-614.yaml',
    'subjects/S20/calibrations/human/emg/mvc/right_rectus_femoris/2026-12-31_22-39-05-602.yaml'],
  times=['2026-12-31T22:39:10.614', '2026-12-31T22:39:05.601'],
  results=['{maximum: 0.00014116712051678786}', '{maximum: 0.00014116712051678791}'],
  in_use='subjects/S20/calibrations/human/emg/mvc/right_rectus_femoris/2026-12-31_22-39-05-602.yaml',
  message='')
```

The newest is first; here the older one is in use. Use one again with [LoadCalibration](LoadCalibration.md).
