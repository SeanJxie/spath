# abc
abc renders 3D scenes by solving the rendering equation via Monte Carlo integration on the CPU.

Several techniques are used to increase speed and quality of the process:
- A Bounding Volume Heiarchy (BVH) is used to accelerate ray-shape intersections.

- Importance sampling is used to decrease variance in the Monte Carlo estimate.
    - For Lambertians, cosine-weighted hemisphere sampling is used.

- Subpixel sampling with multiple samples per pixel for anti-aliasing.
