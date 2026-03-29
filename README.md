
# Raytracer

A CPU/GPU raytracer written in C++ and CUDA, supporting spheres and planes with diffuse lighting.


## Dependencies


Required:
- `cmake` : Build system

Recommanded:
- `CUDA` : GPU renderer

Optional:
- `SDL2` + `SDL2_ttf` : Interactive viewer
- `OpenMP` : CPU multi-threading


## Installation

### Build options

| Syntax              | Description                              | Default |
| ------------------- | ---------------------------------------- | ------- |
| `-DUSE_CUDA=ON/OFF` | GPU renderer (OFF: CPU renderer)         | ON      |
| `-DUSE_SDL=ON/OFF`  | Interactive SDL viewer                   | OFF     |
| `-DUSE_OMP=ON/OFF`  | OpenMP multi-threading (CPU only)        | OFF     |
| `-DDEBUG=ON/OFF  `  | Enable unit tests                        | OFF     |


### How to compile

```bash
cmake -S . -B build <BUILD_OPTIONS>
cmake --build build
```

Examples:
```bash
# GPU renderer, headless
cmake -S . -B build
cmake --build build

# GPU renderer + interactive viewer
cmake -S . -B build -DUSE_SDL=ON
cmake --build build

# CPU renderer with OpenMP
cmake -S . -B build -DUSE_CUDA=OFF -DUSE_OMP=ON
cmake --build build
```


> **Note:** The sequential CPU renderer is too slow for interactive use at
> practical resolutions. Use OpenMP or CUDA when running with SDL.


## Usage

### Render a scene


```bash
# Standard execution
./build/raytracer scenes/scene.json

# Force headless even when compiled with SDL
./build/raytracer --headless scenes/scene.json
```

Creates two output files: `output.png` and `output.ppm`


### Generate a random scene

```bash
python genscene/genscene.py output_scene.json
```

The script generates a JSON scene file with random spheres.


### Interactive viewer controls (SQL Viewer)

- `ESCAPE` → quit
- `A` → Move Left
- `D` → Move Right
- `W` → Move Forward
- `S` → Move Backward

- `Q` → Move Up
- `E` → Move Down

- `LEFT` → Turn Left
- `RIGHT` → Turn Right
- `UP` → Turn Up
- `DOWN` → Turn Down

