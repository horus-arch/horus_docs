# Installation

HORUS runs on Ubuntu 24.04 with [ROS 2 Jazzy](https://docs.ros.org/en/jazzy/Installation.html). It is not released as a
package yet, so it is built from source.

## Build

The messages about the person are a repository of their own, `human_msgs`, which is cloned next to HORUS:

```bash
mkdir -p ~/horus_ws/src && cd ~/horus_ws/src
git clone https://github.com/horus-arch/horus.git
git clone https://github.com/horus-arch/human_msgs.git
```

```bash
cd ~/horus_ws
rosdep install --from-paths src --ignore-src -y
colcon build
source install/setup.bash
```

`rosdep` installs everything that HORUS needs, also ros2_control, BehaviorTree.CPP and MuJoCo for ROS.

## Every terminal

HORUS uses Cyclone DDS and keeps its messages inside the computer. Its launch files, the tool `horus` and Python programs
that use `horus_commander` know that. For `ros2` commands, RViz and other tools, put these lines in `~/.bashrc`:

```bash
source ~/horus_ws/install/setup.bash
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export ROS_AUTOMATIC_DISCOVERY_RANGE=LOCALHOST
```

!!! tip "`ros2 topic list` shows nothing of HORUS"
    The terminal lacks the last two lines. The reason for both is on the page of
    [horus_common](../configuration_and_development/packages/horus_common.md).

When a second computer has to see the topics, start HORUS with `discovery_range:=SUBNET`, and use `SUBNET` in the last line
on both computers.

## Check it

```bash
horus --help
```

```text
usage: horus [-h] command ...

HORUS from the console.

positional arguments:
  command
    status    the mode, and what is wrong
    protocols
              what can be started
    run       run a protocol to its end; Ctrl-C stops it
    move      run one behavior of a device; Ctrl-C stops it
    finish    let the walk that runs end its step; the protocol goes on
    stop      stop what runs, whoever started it
    estop     EMERGENCY STOP of every device
    reset     release the emergency stop
    attend    be the operator, for the topics and services of ROS
    subject   list the subjects, or select one
    mark      mark this moment of the trial, or write the text of a mark
    calibrate
              list the calibrations, run one, or load an older result
    sensor    list the sensors with their buttons, or press one
    device    how a device is, or switch its hardware
    actuators
              switch the actuators of a device on or off
    setup     list the setups, start one, or stop it
    node      list the nodes of the setup, or start or stop one
    export    write what a trial recorded as CSV files, one for each topic
    new       make the package of a new device from its URDF, or change it

options:
  -h, --help  show this help message and exit
```

Every command has its own help, for example `horus run --help`.

## When it does not build

| What you see | What to do |
|---|---|
| `Could not find a package configuration file provided by "human_msgs"` | clone `human_msgs` into the same `src` folder |
| `npm` cannot reach the internet | the page of the operator is built with `npm`. Connect once, or build without `npm` installed: HORUS then runs without its page |
| the computer stops answering while it builds | it has too little memory for so many compilers: `colcon build --parallel-workers 2` |
| `horus: command not found` | this terminal does not know the workspace: `source ~/horus_ws/install/setup.bash` |

Next: the [Quickstart](quickstart.md).
