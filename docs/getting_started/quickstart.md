# Quickstart

A simulated exoskeleton, `exo`, walks. A simulated person wears it, with EMG electrodes, inertial sensors and insoles.
You need no hardware, and about a quarter of an hour.

At the end you have moved a device, stopped it, and have a recorded trial with a table for each signal.

## 1. Start a setup

A **setup** is one file: which devices, which sensors, which protocols. HORUS comes with [three
demos](../configuration_and_development/packages/horus_bringup.md), and this is the first:

```bash
ros2 launch horus_bringup setup.launch.py setup:=demo
```

Leave it running, and ask in another terminal how it is:

```bash
horus status
```

```text
INIT: starting
  subject    none
  waits for  the operator is not connected
  warning    /human/model: no subject: 1.74 m, 73.0 kg, 12 values from the table
  warning    exo: the subject has no measured limit for left_knee_sagittal (knee_range): a normal one counts, or the full range of the device
  warning    exo: the subject has no measured limit for right_knee_sagittal (knee_range): a normal one counts, or the full range of the device
```

| Line | It says |
|---|---|
| the first | the **mode**, and why. In `INIT` something is still missing |
| `waits for` | what is missing. Here an operator: the next command is one |
| `warning` | nothing is broken, and you should know it. Here: nobody was measured yet |

## 2. Choose a subject, and calibrate

Trials and calibrations belong to a subject. The height and the mass give HORUS a body to calculate with:

```bash
horus subject S01 --create --measure height=1.75 --measure mass=70
```

```text
* S01
```

An inertial sensor does not know how it sits on the leg. So the person stands straight and still for a moment, as the
simulated one does now:

```bash
horus calibrate /human/imus pose
```

```text
left_foot: aligned: the strapping corrected by 0.100 rad, it moved by 0.000 rad
left_lower_leg: aligned: the strapping corrected by 0.100 rad, it moved by 0.000 rad
...
```

!!! tip "Calibrate before the device moves"
    The pose counts as zero. After a protocol the device stands at `home`, with the knees a little bent, and every angle would be wrong
    by that much.

## 3. Run a protocol

```bash
horus protocols
```

```text
Home
Walk
ZeroAndWalk
KneeRange
Manual
```

To see it move, start RViz in another terminal first:

```bash
rviz2 -d $(ros2 pkg prefix --share horus_sim)/rviz/exo.rviz
```

```bash
horus run Walk
```

```text
Walk runs. Ctrl-C stops it.
/home/you/horus_data/subjects/S01/trials/2026-12-31_19-52-43
Walk is done
```

The device went home, walked for 10 s, and went home again. HORUS recorded it without being asked. When a recording lacks something, such as the
angles of the person because nobody calibrated, it says so before `Walk is done`.

## 4. Stop it

Run `Walk` again, and stop it in one of these ways:

| You do | What happens |
|---|---|
| ++ctrl+c++ in the terminal of `horus run`, or `horus stop` in another | the device stops, and is ready for the next start |
| `horus finish` | the walk completes its stride, and the protocol goes on with its next step |
| `horus estop` | the **emergency stop**: nothing moves until you type `horus reset` |

!!! warning "Not a safety device"
    The emergency stop of HORUS is software. A real device needs a button that cuts its power.

## 5. Look at the trial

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

`trial.yaml` says what happened, and `recording.mcap` has every signal. As tables, for a spreadsheet or MATLAB:

```bash
horus export ~/horus_data/subjects/S01/trials/2026-12-31_19-52-43
```

It writes one CSV file for each topic, and `events.csv` with the marks. [Record and Read a Trial](../tutorials/a_trial.md)
goes on from here.

## 6. The same from Python

```python
from horus_commander import Horus

with Horus() as horus:
    horus.select('S01')
    outcome = horus.run('Walk')
    print(outcome.reason, outcome.folder)
```

## 7. The same on the page

Open `http://localhost:8080` in a browser while the setup runs. The page chooses the subject, starts and stops protocols,
calibrates sensors and shows their data. It uses the same topics, services and actions as the console, so both can be used at
once.

![The Run page while Walk runs](../assets/images/page_run.webp)

[The Page of the Operator](the_page.md) shows every screen.

## Next

- [Concepts](../concepts/index.md): what happened, and which part did it.
- [Set Up Your Device](../your_device/index.md): the same with a device of your own.
- [Tutorials](../tutorials/index.md): a sensor, a movement and a protocol of your own.
