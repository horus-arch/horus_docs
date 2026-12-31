# Markdown Reference

What a page can use, each shown as its source and as it renders. Everything here comes from
Material for MkDocs and its Markdown extensions, configured in `mkdocs.yml`.

## Notes and warnings

````markdown
!!! note
    A note.

!!! warning "Emergency stop"
    The stop button of the web interface does not replace a physical emergency stop.

??? info "Collapsed until clicked"
    Details that most readers can skip.
````

!!! note
    A note.

!!! warning "Emergency stop"
    The stop button of the web interface does not replace a physical emergency stop.

??? info "Collapsed until clicked"
    Details that most readers can skip.

The kinds are `note`, `info`, `tip`, `success`, `warning`, `danger`, `example`, `quote`.

## Tabs

````markdown
=== "Simulation"

    ```bash
    ros2 launch horus_bringup setup.launch.py setup:=demo
    ```

=== "Hardware"

    ```bash
    ros2 launch horus_bringup setup.launch.py setup:=my_exo
    ```
````

=== "Simulation"

    ```bash
    ros2 launch horus_bringup setup.launch.py setup:=demo
    ```

=== "Hardware"

    ```bash
    ros2 launch horus_bringup setup.launch.py setup:=my_exo
    ```

## Code

````markdown
```cpp title="safety_controller.cpp" hl_lines="2"
if (stopped_) {
  writeStop();
}
```
````

```cpp title="safety_controller.cpp" hl_lines="2"
if (stopped_) {
  writeStop();
}
```

Every block gets a copy button. Inline code is written with single backticks: `ros2 topic list`.

## Tables

```markdown
| Mode | Who moves the device |
|---|---|
| `RUN` | the protocol |
| `RECOVERY` | the tree that follows a failure |
```

| Mode | Who moves the device |
|---|---|
| `RUN` | the protocol |
| `RECOVERY` | the tree that follows a failure |

## Diagrams

````markdown
```mermaid
flowchart LR
  SUP[Supervisor] -->|ExecuteBehavior| GEN[Generator server]
  GEN -->|reference| SAFE[Safety controller]
```
````

```mermaid
flowchart LR
  SUP[Supervisor] -->|ExecuteBehavior| GEN[Generator server]
  GEN -->|reference| SAFE[Safety controller]
```

Mermaid also draws state diagrams (`stateDiagram-v2`) and sequence diagrams (`sequenceDiagram`).

## Parameters

The layout of the configuration pages:

```markdown
### **`reference_timeout`**

Type: `double` Default: `0.1`

:   Seconds without a reference, while a behavior is active, before the stop latches.
```

### **`reference_timeout`**

Type: `double` Default: `0.1`

:   Seconds without a reference, while a behavior is active, before the stop latches.

## Cards

```markdown
<div class="grid cards" markdown>

-   :octicons-shield-check-24: **Supervisor**

    One mode says who may move the device.

-   :octicons-cpu-24: **Control**

    ros2_control tracks the reference in real time.

</div>
```

<div class="grid cards" markdown>

-   :octicons-shield-check-24: **Supervisor**

    One mode says who may move the device.

-   :octicons-cpu-24: **Control**

    ros2_control tracks the reference in real time.

</div>

Icons: any name from [Material Design, Octicons or Font Awesome](https://squidfunk.github.io/mkdocs-material/reference/icons-emojis/),
written as `:octicons-cpu-24:`.

## Buttons

```markdown
[Get started](../getting_started/index.md){ .md-button .md-button--primary }
[How it works](../index.md#how-horus-works){ .md-button }
```

[Get started](../getting_started/index.md){ .md-button .md-button--primary }
[How it works](../index.md#how-horus-works){ .md-button }

## Images

```markdown
![The HORUS logo](../assets/logo.png){ width="240" }
```

![The HORUS logo](../assets/logo.png){ width="240" }

Images are added with `scripts/add_image.py` (see [Writing Documentation](documentation.md#add-an-image)).

## Checklists

```markdown
- [x] The mode goes STANDBY, RUN, STANDBY
- [ ] Press the emergency stop during the walk
```

- [x] The mode goes STANDBY, RUN, STANDBY
- [ ] Press the emergency stop during the walk

## Links

```markdown
[the quickstart](../getting_started/index.md)        <!-- another page: a relative path to its file -->
[a heading](documentation.md#add-a-page)             <!-- a heading: the page and the anchor -->
[ROS 2](https://docs.ros.org/en/jazzy/)              <!-- outside: the full address -->
```

Links between pages point to the `.md` file, so the strict build can check them.
