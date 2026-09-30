import sys
import numpy as np
import matplotlib.pyplot as plt

times = np.loadtxt(sys.argv[1], ndmin=2)
times_only_acc = np.loadtxt(sys.argv[2], ndmin=1)

no_acc_times = times[:,0]
acc_times    = times[:,1]

print(np.mean(no_acc_times / acc_times))


plt.plot(no_acc_times)
plt.plot(acc_times)
plt.plot(times_only_acc)

x_vals = np.linspace(0, 400, 1000)
y_vals = 0.1 * np.log(x_vals)
plt.plot(x_vals, y_vals)

plt.title("BVH Acceleration Comparison")
plt.ylabel("Render Time (s)")
plt.xlabel("Number of Spheres (N)")

plt.legend(["No Acceleration", "BVH Acceleration", "BVH Acceleration 2", "log(N)"])

plt.show()
plt.savefig("times.png")