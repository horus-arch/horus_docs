---
title: HORUS
hide:
  - navigation
  - toc
---

# HORUS

<div class="horus-hero" markdown>
<div class="hero-text" markdown>
<div class="eyebrow">ROS 2 Jazzy · human-interacting robotics</div>
<img class="hero-logo" src="assets/logo.png" alt="HORUS">

**Human Oriented Robotic Unified System**: an open-source framework for robots that physically
interact with people, such as exoskeletons, stimulators and wearable sensors.

<div class="badges"><span class="badge">ROS 2 Jazzy</span><span class="badge">ros2_control</span><span class="badge">BehaviorTree.CPP</span><span class="badge">MuJoCo</span><span class="badge">Python</span><span class="badge">MIT</span></div>

[Get started](getting_started/index.md){ .md-button .md-button--primary }
[Set up your device](your_device/index.md){ .md-button }
[Concepts](concepts/index.md){ .md-button }
</div>
<img class="hero-body" src="assets/images/hero_exo_2.webp" alt="A person wearing a full-body exoskeleton">
</div>

!!! note "Version 0.0.1"
    Big Bang

## How HORUS works

<div class="grid cards" markdown>

-   :octicons-broadcast-24: **Sensing**

    Drivers publish raw data on `/sensors`; HORUS nodes calibrate it per subject.

-   :octicons-pulse-24: **State estimation**

    The calibrated state of the person and the robot, published on `/human`.

-   :octicons-shield-check-24: **Supervisor**

    One mode says whether a device may move: standby, run, recovery, emergency stop. A fault stops everything.

-   :octicons-workflow-24: **Behavior trees**

    The protocol, as XML, run by the supervisor: home, walk, calibrate, recover.

-   :octicons-graph-24: **Generation**

    Plugins turn a behavior into references, by the name of each joint.

-   :octicons-cpu-24: **Control**

    ros2_control tracks it in real time, behind a safety controller, in simulation or on
    the device.

</div>
