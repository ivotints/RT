# RT

![Demo](assets/demo.png)

Real-time ray tracing renderer written in C++17 with SDL3. The project parses custom `.rt` scene files, builds acceleration structures, and renders the scene in an interactive window with camera and object controls.

## Features

- Custom scene parser for `.rt` files.
- Support for camera, ambient light, and point light definitions.
- Primitive rendering for spheres, planes, cylinders, cones, and cubes.
- OBJ mesh parsing for imported geometry.
- BVH acceleration for faster ray traversal.
- Interactive SDL3-based GUI with menu, overlays, and runtime toggles.
- Object and camera manipulation through keyboard and mouse input.

## Repository Layout

- `src/` - application sources, renderer, parser, math, and interaction handlers.
- `include/` - public headers and GLSL-style math helpers.
- `files.rt/` - sample scenes and scene format notes.
- `lib/` - compiled SDL3 and SDL_image libraries with local headers.
- `docs/` - reference notes and useful links.

## Requirements

The project expects a C++17 toolchain and the build tools used by the `Makefile`:

- `g++`
- `make`
- system libraries required by SDL_image and GLFW

SDL3 and SDL_image are bundled in `lib/`. If `lib/` is missing or incomplete, `make` downloads
and optimizes the SDL sources automatically, then places the compiled libraries and headers in `lib/`.

## Build

Build the project with:

```bash
make
```

This compiles the application and builds the local SDL static libraries if they are missing.

Useful targets:

- `make run` - build and launch the default scene at `files.rt/room.rt`.
- `make clean` - remove object files.
- `make fclean` - remove the binary and object files.
- `make fclean-libs` - remove the binary, objects, and locally built SDL libraries.
- `make re` - full rebuild.
- `make valg` - run the project under Valgrind with the provided suppressions.
- `make sani` - run the executable under `compute-sanitizer`.

## Run

Run a scene manually with:

```bash
./rt files.rt/room.rt
```

Any valid `.rt` file can be passed as the single command-line argument.

## Controls

Keyboard and mouse controls are handled in the application at runtime.

- `Esc` - exit.
- `Tab` - switch to the next active object.
- `Shift + Tab` - switch to the previous active object.
- `Ctrl + Tab` - switch to the next active camera.
- `Ctrl + Shift + Tab` - switch to the previous active camera.
- `Arrow keys` - manipulate the active object.
- `W`, `A`, `S`, `D` - move the active camera.
- `Ctrl + W/A/S/D` - rotate the active camera.
- `1` - toggle TLAS visualization.
- `2` - toggle BLAS visualization for the active object.
- `F1` - save the current frame as `render.png` beside the executable.
- `F2` - toggle the ray-traced view.
- `F3` - toggle mesh visualization.
- `F4` - toggle the sepia filter.
- `F5` - toggle 2x supersampling (four times as many render pixels).
- `F6` - toggle cel shading with outlines.
- `F7` - toggle red-cyan stereoscopic rendering.
- `F8` - toggle wave normal perturbation.
- `F9` - toggle checker pattern.
- `F10` - toggle marble pattern.
- `F11` - toggle Perlin noise.
- `F12` - show or hide the render controls panel.
- `Ctrl + M` - toggle the main menu.
- `Ctrl + B` - toggle the background.
- `Ctrl + I` - toggle object information.
- `Ctrl + T` - toggle triangle rendering for the active object.
- `Ctrl + N` - toggle normals for the active object.
- `Ctrl + P` - toggle partial BLAS visualization for the active object.
- `Mouse wheel` - adjust the active camera field of view.
- `Left Click` - interact with the menu.
- `Ctrl + Right Click` - toggle the main menu.

## Scene Format

Scene files use the `.rt` extension. The parser expects whitespace-separated fields and comma-separated vector values.

### Scene elements

- `Camera` or `C` - camera position, direction, and field of view.
- `Ambient` or `A` - global ambient light.
- `Light` or `L` - point light source.

### Objects

Supported object types include:

- `sphere` / `sp`
- `plane` / `pl`
- `cylinder` / `cy`
- `cone`
- `cube`

Objects are defined as:

```text
type    position    direction    scale    material
```

Use `-` for fields that do not apply. Materials can be RGB values or predefined names.

### Parsing rules

- Lines starting with `#` are comments.
- Empty lines are ignored.
- Vector and color components use commas, for example `1,2,3`.
- The parser accepts backward-compatible short names for scene elements.

See `files.rt/format.md` for the complete scene specification and examples.

## OBJ Support

The OBJ importer handles common geometry directives such as `v`, `vt`, `vn`, `f`, `o`, `g`, `usemtl`, and `mtllib`. Non-mesh features such as NURBS and curve definitions are not part of the current implementation.

## Notes

- The project uses compiled SDL3 and SDL_image libraries placed under `lib/`.
- The project does not download or build external SDL libraries during `make`.
