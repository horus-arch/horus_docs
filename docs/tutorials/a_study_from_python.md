# Run a Study from Python

A protocol is the same every time. A study with conditions, or with a loop that closes over a sensor, is easier as a script.
The class `Horus` does everything that the page does.

This one lets the knee swing as far as the thigh contracts:

```python title="scripts/study.py"
--8<-- "tutorials/my_study/scripts/study.py"
```

```bash
ros2 launch horus_bringup setup.launch.py setup:=my_study
```

```bash
ros2 run my_study study.py
```

```text
/home/you/horus_data/subjects/S01/trials/2026-12-31_02-53-00
```

- `horus.program('exo', …)` asks HORUS for the device. Inside the block the script moves it, under the same rules as a
  protocol: the safety controller limits it, and only the devices that it names may move.
- **When the script fails, the device stops.** An error inside the block ends the program in order, and is a mark of the
  trial. When the process dies, HORUS no longer hears its heartbeat, and stops everything.
- `exo.run` waits for the end of a behavior, and `exo.start` does not.
- `horus.read` gives the last message of any topic. With `max_age` data that stopped is an error, not an old value.

The program is recorded as a protocol is: `horus.trial` is the folder.

## Several conditions

```python
import random

with Horus() as horus:
    speeds = [0.4, 0.7, 1.0]
    random.shuffle(speeds)
    with horus.program('exo', name='speeds') as exo:
        for speed in speeds:
            exo.run('home')
            horus.mark(f'speed {speed}')
            exo.run('walk', duration=30, speed=speed)
```

The marks tell later which part of the recording had which speed. Every method is on the page of
[horus_commander](../configuration_and_development/packages/horus_commander.md).
