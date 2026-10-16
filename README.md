# Spath
Spath renders 3D scenes by numerically solving the [rendering equation](https://www.cs.cmu.edu/afs/cs/academic/class/15462-s13/www/lec_slides/86kajiyaRenderingEquation.pdf) via Monte Carlo integration on the CPU.

Several techniques are used to increase speed and quality of the process:
- A Bounding Volume Heiarchy (BVH) is used to accelerate ray-shape intersections.

- Importance sampling is used to decrease variance in the Monte Carlo estimate.
    - For Lambertian BSDF, cosine-weighted hemisphere sampling is used.
    - Next event estimation for light source importance sampling.

- Subpixel sampling with multiple samples per pixel for anti-aliasing.

