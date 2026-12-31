# Record and Read a Trial

Every protocol and every program is recorded, without being asked. Nothing is left out by a list that somebody forgot: the
recording has every topic, but for those that the setup names.

Start a setup, choose a subject and calibrate, as in the [Quickstart](../getting_started/quickstart.md).

## 1. Record

```bash
horus run Walk
```

```text
Walk runs. Ctrl-C stops it.
/home/you/horus_data/subjects/S01/trials/2026-12-31_19-48-44
Walk is done
```

A moment that you want to find again is a **mark**. Press ++enter++ in the terminal of `horus run`, use the button on the
page, or, from anywhere else:

```bash
horus mark "the subject stumbles"
```

```text
mark 1 at 4.22 s: the subject stumbles
```

The moment counts, so mark first and write later: `horus mark "a stumble" --number 1` changes the text of the first one, also
after the trial, until the next one starts.

## 2. The folder

```bash
ls ~/horus_data/subjects/S01/trials/*/
```

```text
calibrations
exo.urdf
human.urdf
once.mcap
parameters.yaml
recording.mcap
setup
subject.yaml
trial.yaml
```

What each of them is for is in [Recording](../concepts/recording.md).

```yaml title="trial.yaml, a part of it"
trial: 2026-12-31_19-48-44
subject: S01
protocol: Walk
devices:
- exo
setup: demo
# ...
start: '2026-12-31T19:48:44.644+00:00'
stop: '2026-12-31T19:49:02.721+00:00'
outcome: completed
# ...
events:
- time: '2026-12-31T19:48:44.654+00:00'
  text: 'RUN: the operator: start Walk'
# ...
- time: '2026-12-31T19:49:02.721+00:00'
  text: 'STANDBY: Walk is done'
marks:
- number: 1
  time: '2026-12-31T19:48:48.866+00:00'
  seconds: 4.221
  text: the subject stumbles
```

The trial says what was used: the calibration files, the settings, the version of the software. So it can be understood later,
and by somebody else.

## 3. As tables

```bash
horus export ~/horus_data/subjects/S01/trials/2026-12-31_19-48-44
```

```text
devices.exo.calibration.values.csv: 9043 rows
...
human.joint_states.csv: 1809 rows
...
/home/you/horus_data/subjects/S01/trials/2026-12-31_19-48-44/export
```

There is one CSV file for each topic, with a line for each message and a column for each value:

```text title="devices.exo.joint_states.csv, the first columns"
time,received,frame_id,left_ankle_sagittal/position,left_hip_sagittal/position,left_knee_sagittal/position
0.00100493431,0.0032324791,base_link,0.05,0.05,0.1
0.0029668808,0.00509309769,base_link,0.05,0.05,0.1
```

`time` is in seconds since the trial started, the same for all files. So two tables can be put side by side. Two more files belong to it:

| File | What it has |
|---|---|
| `contents.csv` | every table with its topic, its number of lines and its rate, and whether its time is `measured` by the sender or only `received` |
| `events.csv` | the marks, and every change of mode |

```text title="events.csv, a part of it"
time,kind,text
0.010,event,RUN: the operator: start Walk
4.221,mark,1 the subject stumbles
18.077,event,STANDBY: Walk is done
```

You need only a few topics? Name them: `horus export <trial> --topics 'joint_states$'`. `--into` writes to another folder.

## 4. In Python

The class `Recording` gives the same tables without files:

```python title="knee.py"
--8<-- "tutorials/knee.py"
```

```bash
python3 knee.py ~/horus_data/subjects/S01/trials/2026-12-31_19-52-43
```

```text
1808 angles, 0.06 degrees apart, at most 0.54
```

!!! example "What such a check is good for"
    The same walk, with the still pose taken after `Home`, where the knees are a little bent: `1809 angles, 5.72 degrees apart`. Nothing
    in HORUS can see that mistake, because it does not know that the person did not stand straight. Two sources of the
    same angle show it at once.

## 5. With the tools of ROS

`recording.mcap` is a rosbag. [Foxglove](https://foxglove.dev/) and [PlotJuggler](https://plotjuggler.io/) open it as it is,
and `ros2 bag` plays it. What was published once, before the trial began, is in a second file, so play both:

```bash
ros2 bag play -i once.mcap -i recording.mcap
```

A program that needs the messages themselves reads the bag as any other:

```python title="read_trial.py"
--8<-- "tutorials/read_trial.py"
```

```text
Walk completed ['a stumble']
9042 messages, right_knee_sagittal from 0.09 to 1.05 rad
```

## A checklist after every trial

1. Does `horus run`, or the page, say that the recording lacks something? Repeat the trial while the person still wears the device.
2. Is the `outcome` the one that you expect?
3. Do the marks have their texts?

What each file has, and what a recording cannot promise, is on the page of
[horus_session](../configuration_and_development/packages/horus_session.md).
