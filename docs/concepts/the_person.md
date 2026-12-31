# The Person

Most frameworks for robots know the robot. HORUS also knows who wears it. This page says what is kept for each subject, how raw
data become data about a person, and when a calibration has to be done again.

## The subject

A subject is a name and a folder. You choose one before you calibrate, and everything that is measured from then on belongs to it.

```bash
horus subject S01 --create --measure height=1.75 --measure mass=70
```

```
~/horus_data/subjects/S01/
├── subject.yaml       the body: measurements, and how far the joints go
├── calibrations/      every result, with the raw data that it was made from
└── trials/            every trial
```

Use a code and not the name of the person: the folders are copied and shared with the data.

- The subject is remembered: after a restart, also the next day, the same one is selected.
- It cannot change while a trial is recorded.
- Without a subject everything works, but calibrations are not saved, and trials go to `no_subject`.

## From raw data to the person

A driver of a sensor knows its sensor and nothing about the person. A **sensing node** turns raw data into data about the
person, with the calibrations of the subject. An **estimator** puts several of them together.

```mermaid
flowchart LR
  subgraph raw["/sensors: raw"]
    emg["EMG<br/>volts"]
    imu["inertial sensors<br/>how the sensor is turned"]
    insole["insoles<br/>pressure, contact"]
  end
  subgraph human["/human: about the person"]
    act["activation of a muscle<br/>0 to 1"]
    seg["how a segment is turned"]
    joints["joint angles"]
    body["the body, in RViz"]
  end
  emg -->|"strongest contraction"| act
  imu -->|"still pose"| seg
  seg -->|"segment by segment"| joints
  joints --> body
```

| Raw | Calibration | Result |
|---|---|---|
| EMG [V] | the strongest contraction of each muscle (MVC) | `/human/emg/muscle_activation`: a share of it |
| inertial sensors | the person stands still | `/human/imus/inertial`: the segment, and not the sensor |
| calibrated segments | none | `/human/joint_states`: the angles of the joints |
| torque sensors and load cells of a device | nothing pushes on them (zero) | the value without its offset |

Something that is not calibrated is **left out**, and never given as if it were right: a muscle without its MVC has no
activation, and a joint without both of its segments has no angle.

A sensor that gives a finished result, such as an insole that says when the heel touches the ground, needs no node: its driver
writes the message itself. The same holds for a suit that gives joint angles.

## Calibrations

A calibration collects data for a few seconds, computes a result, and saves it for the subject. It is a plugin, and
[you can write one](../tutorials/a_new_calibration.md).

```mermaid
flowchart LR
  a["collect<br/>some seconds,<br/>or until Done"] --> b{"is it good?"}
  b -->|yes| c["use it, and save it<br/>for the subject"]
  b -->|no| d["say why.<br/>The old one stays"]
```

- **Units.** A calibration has a result for each muscle, segment or joint, which is called a unit. You can repeat one alone.
- **Nothing is overwritten.** Every result has a file of its own with its time, next to the raw data. An older one can be used
  again.
- **Nothing changes in the middle of a trial.** While a protocol runs, only a step of that protocol can calibrate.
- **Some values are typed.** The highest current that a subject takes is found by hand, and typed into the same place.

### When do I have to do it again?

HORUS loads the newest results when you select the subject. Whether they are still right depends on what happened to the
sensors on the body, and only you know that:

| What happened | EMG (MVC) | Inertial sensors (pose) | Zero of a torque sensor |
|---|---|---|---|
| the setup was started again, and the sensors stayed on the body | still right | **again**, see below | still right |
| the sensors were taken off | **again** | **again** | still right |
| another subject | loaded by itself | **again** | loaded by itself, or measure it |

**Why the pose again?** An inertial sensor without a magnetometer chooses a new heading each time that its driver starts. With the
old pose two segments would stand turned against each other, and a straight knee would look bent. HORUS sees that the driver
is another one, and does not use the old result. For sensors that all find north and keep it, set `common_heading: true` in the settings of the
calibration: then the result stays.

A protocol can demand them: with `needs` it does not start before every unit has a result.

## The body

The body of the subject is a model with 23 segments, like a robot: a URDF with links and joints. With only the height and the
mass it is already complete, because tables give the proportions. Everything that you measure replaces an estimate.

It is used for three things:

1. **Joint angles.** It says which segments a joint connects, and how its axes turn.
2. **RViz and the page.** The person is drawn next to the device.
3. **Limits.** It says how far each joint of a person goes.

Its joints have the same names as those of a device: `right_knee_sagittal` is a knee of both.

## How far the joints go

A device must not bend a knee farther than the person can. The safety controller keeps each joint within what the subject takes:

| Where the limit comes from | When it counts |
|---|---|
| **measured**: a protocol moves the joint, and the subject says stop | it was measured for this subject |
| **typed**: you write it, in degrees | it was typed for this subject. With a measured one too, the narrower counts |
| **a table**: the mean of healthy adults | nothing is known about this joint |

```bash
horus subject S01 --limit right_knee_sagittal=0:95
```

!!! warning "The table is a mean of healthy adults"
    Half of all people go less far, and a patient may go much less far. Type or measure the limits of a patient.

As long as a joint has only the table, HORUS warns before every start.

## Read more

- [Calibrate a Subject](../tutorials/a_subject.md), step by step.
- [horus_human](../configuration_and_development/packages/horus_human.md): how the EMG is filtered, and what the still pose corrects.
- [horus_human_description](../configuration_and_development/packages/horus_human_description.md): the body, its measurements and the sources of its tables.
- [horus_calibration_core](../configuration_and_development/packages/horus_calibration_core.md): the rules of every calibration.
