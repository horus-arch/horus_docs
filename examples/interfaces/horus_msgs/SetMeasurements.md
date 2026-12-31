Write the height and the mass of the selected subject. The body is made again from them:

```bash
ros2 service call /human/model/set_measurements horus_msgs/srv/SetMeasurements \
  "{measurements: {height: 1.80, mass: 75.0}}"
```

```text
horus_msgs.srv.SetMeasurements_Response(success=True, message='')
```

What is not given is not measured, and comes from a table. See [BodyState](../msg/BodyState.md).
