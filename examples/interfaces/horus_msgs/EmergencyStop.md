Press the emergency stop from a terminal, for one second:

```bash
ros2 topic pub --times 4 --rate 4 /horus/supervisor/estop \
  horus_msgs/msg/EmergencyStop "{source: terminal, pressed: true}"
```

Every device stops, and `horus status` says why:

```text
EMERGENCY_STOP: the emergency stop was pressed (terminal)
  subject    S02
  warning    /devices/exo/safety_controller: stopped: emergency stop
  warning    /devices/arm/safety_controller: stopped: emergency stop
```

HORUS stays in `EMERGENCY_STOP` until a reset, `horus reset`, which is refused while the stop is pressed. For your own use, `horus estop` is safer: it goes on until HORUS says that it stopped. It does not replace a physical emergency stop.
