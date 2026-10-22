# Spath

![./img/dragon_pedestal_smooth.png](./img/dragon_pedestal_smooth.png)

Spath renders 3D scenes by numerically solving the [rendering equation](https://www.cs.cmu.edu/afs/cs/academic/class/15462-s13/www/lec_slides/86kajiyaRenderingEquation.pdf) via Monte Carlo integration on the CPU.

Several techniques are used to increase speed and quality of the process:
- A Bounding Volume Heiarchy (BVH) is used to accelerate ray-primitive intersections.

- Importance sampling is used to decrease variance in the Monte Carlo estimate.
    - For Lambertian BSDF, cosine-weighted hemisphere sampling is used.
    - Next event estimation (NEE) for direct light sampling.
    - Multiple importance sampling (MIS) with NEE to combine BSDF and light sampling using the power heuristic.

- Subpixel sampling with multiple samples per pixel for anti-aliasing.

