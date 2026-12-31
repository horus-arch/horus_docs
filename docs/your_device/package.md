# 2. The Package

HORUS needs some files next to the description: which controllers run, which movements exist, what to start. `horus new` writes
them. It is a wizard in the terminal.

```bash
horus new my_knee.urdf --into ~/horus_ws/src
```

It asks what a URDF does not say. Every question has an answer already, and ++enter++ takes it:

| It asks | For the example |
|---|---|
| which joints have a motor, and their names in HORUS | `kneeR` is `right_knee_sagittal`: it finds that by itself |
| position or torque | position |
| the driver | none yet: a **stand-in** of ros2_control that does what it is told |
| the poses | `home`, with every joint at zero |

With `--yes` it asks nothing. At the end:

```text
/home/you/horus_ws/src/my_knee
  CMakeLists.txt                          new
  package.xml                             new
  urdf/my_knee.urdf.xacro                 new
  config/controllers.yaml                 new
  config/behaviors.yaml                   new
  trees/my_knee.xml                       new
  setups/my_knee.yaml                     new
  urdf/my_knee_model.urdf                 new

Build it, and start it:
  colcon build --packages-select my_knee && source install/setup.bash
  ros2 launch horus_bringup setup.launch.py setup:=my_knee
  horus actuators my_knee on && horus run Home        # in another terminal
```

## What each file is for

```mermaid
flowchart LR
  setup["<b>setups/my_knee.yaml</b><br/>what runs"] --> urdf["<b>urdf/</b><br/>the joints and the driver"]
  setup --> controllers["<b>config/controllers.yaml</b><br/>limits and stops"]
  setup --> behaviors["<b>config/behaviors.yaml</b><br/>the movements"]
  setup --> trees["<b>trees/my_knee.xml</b><br/>the protocols"]
```

| File | You change it in |
|---|---|
| `urdf/my_knee_model.urdf` | your description, with the names of HORUS |
| `urdf/my_knee.urdf.xacro` | [step 3](driver.md): it names the driver |
| `config/controllers.yaml` | [step 4](limits.md) |
| `config/behaviors.yaml` | [step 5](behaviors.md) |
| `trees/my_knee.xml` | [step 7](protocol.md) |
| `setups/my_knee.yaml` | steps 6 and 7 |

They are yours. Change them by hand, or run `horus new ~/horus_ws/src/my_knee` to answer the questions again: a file that you
changed stays as it is.

## Check it

```bash
cd ~/horus_ws && colcon build --packages-select my_knee && source install/setup.bash
```

```bash
ros2 launch horus_bringup setup.launch.py setup:=my_knee
```

In another terminal:

```bash
horus device my_knee
```

```text
my_knee: the actuators are off
  right_knee_sagittal          0.000 rad
```

A device starts with its actuators off. It is connected and it measures, and nothing moves it. Switch them on, and go home:

```bash
horus actuators my_knee on
```

```bash
horus run Home
```

```text
Home runs. Ctrl-C stops it.
/home/you/horus_data/subjects/no_subject/trials/2026-12-31_19-57-20
Home is done
```

You have a device in HORUS. The page works with it already, and so do trials, the emergency stop and Python. Only the motor
is missing.

Next: [3. The driver](driver.md)
