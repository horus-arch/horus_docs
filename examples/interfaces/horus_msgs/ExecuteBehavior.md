Run a behavior from a program. A device moves only while a protocol or a program of it runs, so first say that a program moves the exoskeleton (with the heartbeat of [SupervisorCommand](../srv/SupervisorCommand.md)):

```bash
ros2 service call /horus/supervisor/command horus_msgs/srv/SupervisorCommand \
  "{command: 6, protocol: by hand, requester: terminal, devices: [exo]}"
```

```bash
ros2 action send_goal --feedback /devices/exo/generator_server/execute_behavior \
  horus_msgs/action/ExecuteBehavior "{behavior: home}"
```

```text
Feedback:
    progress: 0.003313681110739708
...

Result:
    message: ''

Goal finished with status: SUCCEEDED
```

Then say that it is done:

```bash
ros2 service call /horus/supervisor/command horus_msgs/srv/SupervisorCommand \
  "{command: 7, requester: terminal}"
```

In Python, `with horus.program('exo') as exo: exo.run('home')` does all of this.
