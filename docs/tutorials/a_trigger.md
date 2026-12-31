# Send a Trigger

HORUS records its devices and sensors with one clock. A camera, a force plate or an ultrasound often records **by itself**, with a
clock of its own. A pulse that both recordings have lines them up.

| Question | Answer | Where |
|---|---|---|
| **when** is the pulse? | at a step of the protocol, `<SendTrigger/>` | the tree |
| **who** makes it? | a driver with a sync output | `triggers` in the setup |

A protocol without that step sends none. So going home gives no pulse.

## 1. Who makes the pulse

Every driver with a service of the type `std_srvs/Trigger` can. HORUS calls it, and the driver switches its pin. Then it says
**when** that was, on a topic `trigger`:

```python title="scripts/pulse_box.py"
--8<-- "tutorials/my_study/scripts/pulse_box.py"
```

This one has no pin, and only says the time. Many motion capture and EMG base stations have a sync output, and a small board with
one digital pin does it too.

## 2. The setup

```yaml title="setups/my_trigger.yaml"
--8<-- "tutorials/my_study/setups/my_trigger.yaml"
```

`triggers` is a list. All of them get the call at the same moment.

## 3. The protocol

```xml title="trees/my_trigger.xml"
--8<-- "tutorials/my_study/trees/my_trigger.xml"
```

Two pulses are better than one: when both clocks run differently, the second one shows it.

## 4. Run it

```bash
ros2 launch horus_bringup setup.launch.py setup:=my_trigger
```

```bash
horus run WalkWithTrigger
```

The times of the pulses are in the trial:

```bash
horus export $(ls -td ~/horus_data/subjects/*/trials/* | head -1) --topics trigger
```

This is in the file that it writes, in the folder `export` of the trial:

```text title="sensors.pulse_box.trigger.csv"
time,received,time_ref/sec,time_ref/nanosec,source
3.01839471,3.01865983,0,0,pulse_box
12.0565195,12.0566971,0,0,pulse_box
```

`time` is in seconds since the start of the trial, as in every other file. When the camera has its pulses at 1.200 s and 10.238 s, its
clock is 1.818 s behind.

## When it does not come

The step waits until the trial is recorded, so a pulse is never before the recording. When a driver does not answer within
4 s, or says that it cannot, the protocol **goes on with a warning**, and the warning is in the trial. A lost pulse should not
stop a person in the middle of a walk.
