# Write a Generator

A **generator** computes a movement. A **behavior** is a generator with settings and a name. Look at
[those that exist](../configuration_and_development/packages/horus_generators.md) first: another pose or another walk is only
a few lines of settings.

This one swings a joint around the place where it is, as far as an input says.

## 1. The class

It derives from {{ api('horus_generator_core::Generator') }}. `start` begins from where the joints are, `update` is called in
every step, and gives the next command of each joint by its name:

```cpp title="src/swing.cpp"
--8<-- "tutorials/my_study/src/swing.cpp"
```

Three things to look at:

- **Nothing jumps.** It starts at the position of the joint, and the swing grows from zero. HORUS limits the speed of a joint
  in position, but a movement that is smooth is the work of the generator.
- **An input may change while it runs.** `inputs` names it, `check` refuses a wrong value before anything changes, and `set`
  goes to the new value little by little. The page shows a slider for it, and a program can set it.
- **It knows no topic and no device.** So the same class runs on every device that has the joint, and in a unit test.

A generator that needs a sensor reads it by name from the first argument of `update`, `now`. See
[horus_generator_core](../configuration_and_development/packages/horus_generator_core.md).

## 2. The plugin

One file names all plugins of the package. `Swing` is the first one:

```xml title="plugins.xml"
--8<-- "tutorials/my_study/plugins.xml"
```

## 3. The behavior

A second file of settings goes over the one of the device:

```yaml title="config/behaviors.yaml"
--8<-- "tutorials/my_study/config/behaviors.yaml"
```

## 4. Run it

```bash
ros2 launch horus_bringup setup.launch.py setup:=my_study
```

```bash
horus move exo swing --duration 5 --input amplitude=0.05
```

```text
exo swing runs. Ctrl-C stops it.
```

A wrong value is refused, and the device does not move:

```bash
horus move exo swing --duration 5 --input amplitude=2.0
```

```text
exo swing runs. Ctrl-C stops it.
horus: exo swing: amplitude goes from 0 to 0.3 rad
```

## In torque

A generator may command `effort` instead of `position`. The device then has to say what the joint does when no behavior moves
it, and what carries its weight. See [A Device in Torque](a_device_in_torque.md).
