The body of the selected subject, of whom only the height and the mass were measured:

```bash
ros2 topic echo --once /human/model/state
```

```yaml
subject: S02
proportions: male
estimated:
- ankle
- lower_leg
- upper_leg
- hip_half_width
- shoulder_height
- shoulder
- upper_arm
- forearm
- hand
- foot_length
height: 1.7999999523162842
mass: 75.0
problem: ''
```

What `estimated` names comes from the table of `proportions`. `limits`, left out here with the other fields, says how far each joint goes: `horus subject --limits` shows it.
