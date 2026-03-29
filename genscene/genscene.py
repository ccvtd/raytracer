import json
import random
import sys

width = 2560
height = 1600

n_spheres = 500

x_min = 300
x_max = 5000 # wall position

y_min = -700 # floor height
y_max = 1000

z_min = -2000
z_max = 2000

radius_min = 10
radius_max = 80


def generate_scene():

    scene = {
        "window": {"width": width, "height": height},
        "camera": {
            "initial_position": [0, 0, 0],
            "initial_direction": [1, 0, 0]
        },
        "light": {"initial_position": [-100, 1000, 0]},
        "shapes": [
            
        ]
    }

    # keep your existing shapes
    base_shapes = [
        {
            "name": "floor",
            "type": "plane",
            "position": [0, y_min, 100],
            "vector": [0, 1, 0],
            "color": [255, 255, 255]
        },
        {
            "name": "wall",
            "type": "plane",
            "position": [x_max, 2000, 100],
            "vector": [-1, 0, 0],
            "color": [150, 200, 255]
        }
    ]

    scene["shapes"].extend(base_shapes)

    # generate n_spheres spheres
    for i in range(n_spheres):
        sphere = {
            "name": f"auto_{i}",
            "type": "sphere",
            "center": [
                random.randint(x_min, x_max),
                random.randint(y_min, y_max),
                random.randint(z_min, z_max)
            ],
            "radius": random.randint(radius_min, radius_max),
            "color": [
                random.randint(0, 255),
                random.randint(0, 255),
                random.randint(0, 255)
            ]
        }
        scene["shapes"].append(sphere)

    return scene


if __name__ == "__main__":

    if(len(sys.argv) < 2):
        print(f"Usage: python {sys.argv[0]} <output file>")
        exit()

    scene = generate_scene()
    # write file
    with open(sys.argv[1], "w") as f:
        json.dump(scene, f, indent=4)

