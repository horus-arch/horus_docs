# The Page of the Operator

The page runs in a browser, on the computer of HORUS or on a tablet next to the person. It is one way to use HORUS. Everything on it
can also be done from the console and from Python.

```bash
ros2 launch horus_bringup horus.launch.py
```

Open `http://localhost:8080`. The menu follows the order of a session, from top to bottom.

## The bar on top

It is on every screen:

| Part | Meaning |
|---|---|
| the mode, and next to it the reason | [what may happen now](../concepts/modes_and_safety.md) |
| the lights | one for each device and sensor: green works, yellow warns, red is an error or silent, grey is stopped or switched off |
| the subject, `recording` | whose data are written, and whether they are |
| **STOP** | the emergency stop of every device. It works as soon as you press, before you let go |

!!! warning "STOP is not a safety device"
    It is a button on a page in a network. Keep the physical one in your hand.

## 1. Setup

![The Setup screen, with a list of setups and a subject for each](../assets/images/page_setup.webp)

Choose the subject first, then press `Start`. Some sensors need to know the person before they start, such as the size of an
insole. `Stop` ends the setup when no device may move.

In the console: `horus setup`, `horus setup demo`, `horus setup stop`.

## 2. Subjects

![The Subjects screen, with the body measurements](../assets/images/page_subjects.webp)

Make a subject, or choose another one while the setup runs. With the height and the mass the body is complete, and everything that you
measure replaces an estimate. Further down is how far each joint may go.

In the console: `horus subject S01 --create --measure height=1.75`, `horus subject S01 --limits`.

## 3. Calibration

![The Calibration screen, with a card for each sensor and each node](../assets/images/page_calibration.webp)

- **Sensors** shows whether each driver sends, its data under `Data`, and the buttons that the driver has itself.
- **Calibrations** has a line for each muscle, segment or joint. A green tick means that a result is in use. The clock next to
  it opens the saved results, to use an older one again.

In the console: `horus calibrate`, `horus calibrate /human/emg mvc`.

## 4. Run

![The Run screen while a protocol runs](../assets/images/page_run.webp)

| Card | What you do there |
|---|---|
| **Now** | `Finish` lets a walk complete its stride. `Stop and go to standby` ends the protocol at once |
| **Actuators** | switch them on when the person is ready, and off again |
| **By hand** | values that the behavior takes while it runs |
| **Marks** | press when something happens, write later what it was |
| **Protocols** | start one. A button that is grey says why |
| **Session** | the subject, the trial, its folder, and what the last recording lacks |

In the protocol `Manual`, `By hand` has a slider for each joint. Its ends are the limits of this subject on this device:

![The sliders of the protocol Manual](../assets/images/page_manual.webp)

In the console: `horus actuators exo on`, `horus run Walk`, `horus finish`, `horus stop`, `horus mark "a stumble"`.

## 5. System

![The System screen, with warnings, devices and nodes](../assets/images/page_system.webp)

When something is wrong, look here first. `What is wrong` has the same lines as `horus status`. Below it you can switch a device off
to take it from the person, or restart one sensor, for example after its battery was changed. The others go on.

In the console: `horus status`, `horus device exo off`, `horus node /sensors/emg stop`.

## On a tablet or another computer

HORUS runs on the computer next to the device, and the page can be open on any other one in the same network, to look and to
control. That is off until you start HORUS with:

```bash
ros2 launch horus_bringup horus.launch.py web_address:=0.0.0.0
```

Ask that computer for its address:

```bash
hostname -I
```

Then open `http://<address>:8080` on the tablet. When it does not open, a firewall may block the port 8080 (the page) or 8765 (its
link to HORUS), or the network keeps its devices apart, as some guest networks do.

- **There is no password.** Whoever is in this network can command HORUS, so use one that you trust.
- **The page that starts a protocol is its operator.** When you close it, or its connection is lost, while a device moves, that is an emergency stop. Turn off
  the screen lock of the tablet.

## Read more

[horus_web](../configuration_and_development/packages/horus_web.md): how the page is made, when a button is grey, and how to add a view for a
new message.
