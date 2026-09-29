# Takes a list of points and plots them

import sys

import matplotlib.pyplot as plt

path = sys.argv[1]
with open(path, "r") as f:
    lines = f.readlines()

xs = []
ys = []
zs = []
for s in lines:
    x, y, z = map(float, s.split())
    xs.append(x)
    ys.append(y)
    zs.append(z)

fig = plt.figure()
ax = fig.add_subplot(projection="3d")

ax.scatter(0, 0, 0, c="red")
ax.scatter3D(xs[::10], zs[::10], ys[::10])

ax.set_xlim(-1, 1)
ax.set_zlim(-1, 1)
ax.set_ylim(0, 1)

ax.set_xlabel("x")
ax.set_ylabel("z")
ax.set_zlabel("y")
plt.show()