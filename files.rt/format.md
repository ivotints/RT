# RT Scene File Format Specification

## File Extension
`.rt`

## Comments
Content after `#` considered comment and deletet by parser

---

## Scene Elements

### Camera

```
Camera    position    direction    fov
```

**position**: x,y,z coordinates (floats)
- Camera location in world space

**direction**: x,y,z normalized vector (floats)
- Direction camera is facing

**fov**: Field of view angle (float)
- Angle in degrees (typical: 60-90)

**Example:**
```
Camera    -14,5,0    -1,0,0    70
```

**Short name:** `C` (backward compatible)

---

### Ambient Light

```
Ambient    ratio    color
```

**ratio**: Light intensity (float 0.0-1.0)
- Global ambient light strength

**color**: RGB values (integers 0-255)
- Ambient light color

**Example:**
```
Ambient    0.2    255,155,55
```

**Short name:** `A` (backward compatible)

---

### Directional Light

```
Light    position    ratio    color
```

**position**: x,y,z coordinates (floats)
- Light source location

**ratio**: Light intensity (float 0.0-1.0)
- Brightness multiplier

**color**: RGB values (integers 0-255)
- Light color

**Example:**
```
Light    -10,7,0    0.3    255,255,255
```

**Short name:** `L` (backward compatible)

---

## Object Definition Format

```
type    position    direction    scale    material
```

All fields are **required** (use `-` if field doesn't apply to object type).

### Field Definitions

**type**: Object identifier
- `sphere` (short: `sp`) - Sphere
- `plane` (short: `pl`) - Plane
- `cylinder` (short: `cy`) - Cylinder
- `cone` (short: `cone`) - Cone
- `cube` (short: `cube`) - Cube

**position**: x,y,z coordinates (floats)
- Format: `x,y,z`
- Example: `0,0,1.5` or `1.5,2.3,0`

**direction**: Normalized direction vector (floats)
- Format: `x,y,z`
- Defines object orientation
- Use `0,0,1` as default
- Use `-` if object doesn't need direction (parsing defaults to `0,0,1`)

**scale**: Object scaling (floats)
- Single value: `2` -> uniform scale (2,2,2)
- Three values: `2,1,3` -> non-uniform scale (x,y,z)
- Use `-` for objects where scale doesn't apply (defaults to `1,1,1`)

**material**: Color or material name
- RGB: `255,128,0` (integers 0-255)
- Predefined: `glass`, `metal`, `red`, `blue`, etc.

---

## Examples

### Complete Scene
```
# Camera setup
Camera    -14,5,0    -1,0,0    70

# Lighting
Ambient    0.2    255,255,255
Light      -10,7,0    0.7    255,255,255

# Objects
# Ellipsoid sphere
sphere    0,0,1.5       0,0,1         2,1,1       glass

# Standard unit sphere (short name)
sp        5,0,0         -             1           255,255,255

# Ground plane
plane     0,0,0         0,1,0         -           128,128,128

# Tall rotated cube
cube      1,2,3         0.707,0,0.707 0.5,2,0.5   red

# Horizontal cylinder (short name)
cy        0,0,0         1,0,0         0.5,3       metal

# Standard cone
cone      0,2,0         0,1,0         1,2         255,0,0
```

### Short Name Variants
```
C     -14,5,0    -1,0,0    70
A     0.2        255,255,255
L     -10,7,0    0.7       255,255,255
sp    0,0,0      -         1          red
pl    0,0,0      0,1,0     -          255,255,255
```

---

## Parsing Rules

1. **Whitespace-separated fields**
   - Multiple spaces/tabs allowed between fields

2. **`-` converts to default value**
   - Direction: `0,0,1`
   - Scale: `1,1,1`

3. **Commas separate vector/color components**
   - No spaces within comma-separated values
   - `1,2,3` (yes) |  `1, 2, 3` (no)

4. **No commas between fields**
   - Only within vector/color values

5. **Case sensitivity**
   - Type names are case-insensitive
   - `Camera`, `camera`, `CAMERA` all valid

---

## Error Handling

### Invalid Lines
Lines with parsing errors are **skipped** and logged as warnings:

**Insufficient parameters:**
```
sphere    0,0,0    # Missing direction, scale, material
# Warning: Line 5: Insufficient parameters for 'sphere' (expected 5, got 2)
```

**Invalid number format:**
```
sphere    0,abc,0    -    1    red
# Warning: Line 8: Invalid float value 'abc' in position field
```

**Invalid vector format:**
```
sphere    0,0,0    1,2    1    red  # Direction needs 3 values
# Warning: Line 10: Invalid vector format '1,2' (expected 3 components)
```

**Unknown object type:**
```
triangle    0,0,0    -    1    red
# Warning: Line 12: Unknown object type 'triangle'
```

### Warning Format
```
Warning: Line <line_number>: <error_description>
```

### Parsing Behavior
- Invalid lines are skipped
- Parser continues to next line
- Scene renders with valid objects only
- Summary printed at end:
  ```
  Parsed: 15 objects, 1 camera, 3 lights
  Warnings: 3 lines skipped
  ```

---

## Reserved Keywords

### Object Types
`sphere`, `sp`, `plane`, `pl`, `cylinder`, `cy`, `cone`, `cube`

### Scene Elements
`Camera`, `C`, `Ambient`, `A`, `Light`, `L`

### Materials
`glass`, `metal`, `red`, `blue`, `green`, `yellow`, `white`, `black`

---

## Notes

- **Direction vectors** should be normalized (length = 1), but parser can normalize them automatically
- **RGB values** are clamped to 0-255 range
- **Ratio values** are clamped to 0.0-1.0 range
- **Empty lines** are ignored
- **Trailing whitespace** is ignored
```