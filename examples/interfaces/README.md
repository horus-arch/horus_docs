# Interface examples

One hand-written example per service, action and standalone message of HORUS, shown on that
interface's page under **Example**. A message that is only a part of other interfaces needs none.
A missing example fails the docs build.

## Where

```
examples/interfaces/<package>/<Name>.md      e.g. examples/interfaces/horus_msgs/SupervisorCommand.md
```

## What

A few lines of Markdown, no heading: one sentence on when it is used, then the command with the
real topic, service or action name, and what the reader should see.

````markdown
Ask the supervisor to start the `Trial` protocol from the command line:

```bash
ros2 service call /horus/supervisor/command horus_msgs/srv/SupervisorCommand "{command: 0, tree: Trial}"
```

The reply says `success: true` and the mode goes to `RUN` on `/horus/supervisor/state`.
````
