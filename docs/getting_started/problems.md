# Problems

What HORUS says when something is wrong, why, and what to do. Search this page for a part of the text that you see.

**Always look in this order:**

1. `horus status`: the mode, its reason, what it waits for, and every warning.
2. The terminal of the launch file: a setting that is refused is named there, and also why a program ended.
3. `ros2 topic echo --once /diagnostics`: what each node says about itself.

## Nothing is there

| You see | Why | Do this |
|---|---|---|
| `ros2 topic list` shows nothing of HORUS | the terminal uses another middleware, or looks elsewhere | add the [two lines](installation.md#every-terminal) to `~/.bashrc`, and open a new terminal |
| `the supervisor is silent`, `the session is silent` | no setup runs, or one runs in another `ROS_DOMAIN_ID` | start a setup, or use the same number in both terminals |
| `a HORUS runs already: stop it first` | another setup runs on this computer | `horus setup stop`, or Ctrl+C in its terminal |
| `no launcher runs` | `horus setup` needs `horus.launch.py`; a setup that was started with `setup.launch.py` has no launcher | start `ros2 launch horus_bringup horus.launch.py` |
| `is not a setup` | the name is wrong, or the package was not built | the name of the file without `.yaml`; build, and `source install/setup.bash` |

## It stays in INIT

`horus status` says what it waits for:

| `waits for` | Why | Do this |
|---|---|---|
| `the operator is not connected` | normal: nobody sends a heartbeat. `horus run`, the page and Python do it by themselves | nothing. For plain ROS commands, run `horus attend` in a terminal |
| `/sensors/emg is stopped: start it` | somebody stopped a sensor that the setup calls `critical` | `horus node /sensors/emg start` |
| `/sensors/imus: it cannot be configured` | its driver did not find the sensor: its output in the terminal says why | connect the sensor, then `horus node /sensors/imus start` |
| `/sensors/imus: it cannot be configured within 60 s (transition_timeout)` | the sensor needs longer to connect. It may be connected a moment later | `horus node /sensors/imus start`. If it is always so slow, set `/horus/lifecycle_manager: {transition_timeout: 120.0}` under `settings` in the setup |
| `the emergency stop '…' has not spoken yet` | a real button is named in the setup, and its node sends nothing | start its node, and look at the name in `buttons` |
| a device, with `its controllers cannot be …` or `is not loaded` | a controller did not start: often a wrong setting | the terminal of the launch file names the setting |

## A start is refused

Nothing moved, and there is no trial. The text is the reason:

| Text | Why | Do this |
|---|---|---|
| `not possible in INIT` | something is still missing | see above |
| `<device>: the actuators are off` | actuators start switched off | `horus actuators <device> on` |
| `not calibrated: /human/emg mvc right_soleus` | the protocol needs this calibration | `horus calibrate /human/emg mvc` |
| `its safety controller has not taken the limits of the subject` | the device does not have the limits of this person yet | wait two seconds and start again. If it stays, the text goes on with the limit that is refused |
| `still has the calibrations and limits of X, not of Y` | the subject was changed a moment ago | start again |
| `the recorder is not ready` | it is starting, or the disk is full | wait. `horus status` says when the disk is the reason |
| `<device> has no behavior 'wlak'` | a name in the tree is not in `behaviors.yaml` | write the same name in both |
| `the position of <joint> is not known` | the driver gave no position of this joint for more than 0.05 s (`position_timeout`): its encoder failed, or its link is not reliable | look at `horus status` and at the link of the driver |
| `there is no protocol 'x'` | it is not under `start` in the setup | `horus protocols` lists them |
| `the operator has only just connected: ask again` | a heartbeat must be there for one second | start again |

## It stopped by itself

After an emergency stop: read the reason, repair it, `horus reset`.

| Reason | Why | Do this |
|---|---|---|
| `<joint> left its range` | the joint went more than 0.05 rad beyond its limit | too much weight or too low gains; or the zero of the encoder is wrong |
| `<joint> moved too fast` | faster than one and a half times its limit in the URDF | look at the velocity limit, and at the behavior |
| `<joint> has too much torque` | the measured torque was above its limit | something blocks the joint, or the sensor has an offset |
| `the reference was lost` | the generator server gave nothing for 0.1 s | it crashed, or the computer was too busy: look in the terminal |
| `the operator was lost` | the page was closed, or the program ended, while the device could move | keep the page open; on a tablet turn off the screen lock |
| `its program (ros2_control_node) ended` | the driver crashed | start the setup again. A reset cannot help |
| `the hardware '…' is inactive` | the driver said that the device failed | look at its cable and power, then `horus reset` starts it again |

## It does not move, or not as expected

| You see | Why | Do this |
|---|---|---|
| the protocol runs, and the joint stays | the reference is outside the range: the joint is at its limit | `horus subject S01 --limits`; look at the `<limit>` in the URDF |
| a device hardly moves in any behavior | flexion is negative in its driver, and the limits of a person count flexion as positive | turn the sign in the driver, see [the names](../concepts/index.md#the-names) |
| `did not arrive: it is at 0.300 rad and should be at 0.100 rad` | the joint is weaker than the load, or slower than the time that it has | more time in `times`, a higher gain, or a larger `arrive_tolerance` |
| the warning `Controller Manager has bad periodicity` | the control loop is not as regular as its rate asks. Without a real-time kernel this is normal | on a simulated device nothing. On a real one, use a real-time kernel before you go near its limits |
| the leg falls after a behavior | the joint is in torque, and `on_idle` is `0.0` | see [what a joint does then](../concepts/modes_and_safety.md#what-a-joint-does-then) |
| `the safety controller does not let it reach the device` | the mode changed, or another node writes into the safety controller | `horus status` |

## Calibration

| You see | Why | Do this |
|---|---|---|
| a segment is not calibrated any more after a restart | the inertial sensors chose a new heading | take the still pose again, see [when](../concepts/the_person.md#when-do-i-have-to-do-it-again) |
| `the signal is too weak: its highest value was …` | the muscle was not contracted, or the electrode is off | look at the envelope: `ros2 topic echo --once /human/emg/envelope` |
| `it was not at rest: the value changed by …` | something pushed on it while it collected | bring the device to rest, and repeat |
| nothing can be calibrated | a protocol runs | wait until it is done |
| the angles of the person are all wrong by some degrees | the person did not stand straight during the pose. On the demo: it was taken after a protocol, with the knees bent at `home` | take the pose again: upright, feet parallel, knees and pelvis forward |

## Recording

| `THE RECORDING:` | Why | Do this |
|---|---|---|
| `no joint angle of the person: is the pose calibrated?` | there are inertial sensors, and no pose | `horus calibrate /human/imus pose`, then repeat the trial |
| `/sensors/imus/inertial: nothing for 0.31 s, 4.2 s after the start` | messages are missing at that moment | look at the radio of the sensor, and at how busy the computer was |
| `only 150 MB are free` | the disk is almost full | make space: with less than 200 MB no trial starts |

## The page

| You see | Why | Do this |
|---|---|---|
| `NO CONNECTION` | no setup runs, or the bridge has another port | start it; the address of another bridge is `?bridge=<port>` |
| the browser finds nothing at port 8080 | HORUS was built without `npm`, or started with `web:=false` | the launch file says that there is no page. Install `npm`, and build `horus_web` again |
| a tablet finds nothing | the page is open for this computer only | `web_address:=0.0.0.0`, see [on a tablet](the_page.md#on-a-tablet-or-another-computer) |
| a button is grey | HORUS would refuse it now | the reason is next to it |

## Nothing here helps

Write an [issue](https://github.com/horus-arch/horus/issues) with the output of `horus status`, the last lines of the
launch file, and the folder `setup/` of a trial, which has every file and version that ran. Look into it first: a password that you wrote into
a setup is in it too.
