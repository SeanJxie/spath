import sys
import numpy as np
import pyvista as pv
import matplotlib as mpl

boxes = np.loadtxt(sys.argv[1], ndmin=2)
#shapes = np.loadtxt(sys.argv[2], ndmin=2)

children = boxes[1:]
root = boxes[0]

def make_box(data):
    xmin, ymin, zmin, xmax, ymax, zmax = data[:-1]

    return pv.Box(bounds=(
        xmin, xmax,
        ymin, ymax,
        zmin, zmax
    ))

def make_sphere(data):
    x, y, z, r = data
    return pv.Sphere(radius=r, center=(x, y, z))

plotter = pv.Plotter()

# Shapes
# for shape in shapes:
#     plotter.add_mesh(
#         make_sphere(shape),
#         style="surface",
#         color="black",
#         line_width=1
#     )

cmap = mpl.colormaps["Accent"]
colour_map = [mpl.colors.to_hex(cmap(i)) for i in range(256)]

# Individual shape AABBs
for box in boxes[:-1]:
    plotter.add_mesh(
        make_box(box),
        style="wireframe",
        color=colour_map[int(box[-1])],
        line_width=2
    )

# Root AABB
plotter.add_mesh(
    make_box(root),
    style="wireframe",
    color="red",
    line_width=4
)

plotter.show_axes()
plotter.show()