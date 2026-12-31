# Recording

Every run is recorded, without a button. This page says what is kept, whose time the data have, and how to find
something again a year later.

## A trial

A trial is the folder of one run of a protocol or of a program. It opens by itself when the run starts, and closes
when it is over. What HORUS does before and after is not recorded, and a protocol that is no data can say
so with `record: false`.

```
~/horus_data/subjects/S01/trials/2026-12-31_19-43-47/
├── trial.yaml         what happened: protocol, outcome, events, marks
├── recording.mcap     every topic, as a compressed rosbag
├── once.mcap          what was published once, before the trial began
├── parameters.yaml    every setting of the nodes of HORUS
├── setup/             the setup that ran, with every file it used, and the version of each package
├── calibrations/      the calibrations that were in use, with their raw data
├── subject.yaml       the body of the subject, as it was then
├── exo.urdf           the model of each device
└── human.urdf         the model of the person
```

The folder has its own copy of everything, so it is **complete without the rest**. You can copy it to another computer, and
correct the files of the subject later: this trial stays as it was.

## What `trial.yaml` says

| Part | For example |
|---|---|
| who and what | subject, protocol, devices, start and end |
| how it ended | `completed`, `stopped`, `failed`, `emergency_stop` or `interrupted` |
| the calibrations | which file each muscle and each segment used, or that there was none |
| the events | every change of mode with its reason, every warning, every setting that was changed |
| the marks | the moments that you marked |
| what is missing | `problem`: a sensor that was silent, no joint angle of the person |

Read `problem` after every trial. `horus run` prints it, and the page shows it, so you can repeat the trial while the person
still wears the device.

## Marks

A mark is a moment that you want to find again: a stumble, the start of a task. Press Enter in the terminal of `horus run`, or
the button of the page, or:

```bash
horus mark "the subject stumbles"
```

The moment counts, so it is marked at once. Its text can come later.

## Whose time is it?

Each message has up to three times. For an analysis use the first one that you have:

| Time | What it is | Use it for |
|---|---|---|
| the **stamp** in the header | when it was measured, says the driver | everything, whenever the message has one |
| the time it was **sent** | when the node published it | |
| the time it was **received** | when the recorder took it. It can be a little later | messages without a stamp |

Two sensors can be compared by their stamps, because their drivers give them in the clock of the computer. A system that
records by itself, such as a camera, has another clock. For those a protocol
[sends a trigger](../tutorials/a_trigger.md): one pulse that is in both recordings.

## After the trial

| You want | Use |
|---|---|
| tables for a spreadsheet, MATLAB or pandas | [`horus export`](../tutorials/a_trial.md): one CSV file for each topic |
| to look at the signals | the file `recording.mcap` in [Foxglove](https://foxglove.dev/) or [PlotJuggler](https://plotjuggler.io/) |
| to play it again into ROS | `ros2 bag play -i once.mcap -i recording.mcap` |
| your own program | `Recording` of the Python package `horus_commander` |

!!! note "Export before you update"
    A recording has the messages as they were on that day. When a definition of a message changes later, `horus export` says which
    topics it cannot read any more. Export what you need with the version that recorded it.

## What is never deleted

HORUS deletes no recording. One that belongs to no trial, for example after a crash, is in `~/horus_data/unassigned`. With less
than 2 GB free it warns, and with less than 200 MB no trial starts.

## Read more

- [Record and Read a Trial](../tutorials/a_trial.md), step by step.
- [horus_session](../configuration_and_development/packages/horus_session.md): every rule and setting.
