# abc
abc renders 3D scenes by solving the rendering equation via Monte Carlo integration.

Several techniques are used to increase speed and quality of the process:
- A Bounding Volume Heiarchy (BVH) is used to accelerate ray-shape intersections.
- Importance sampling is used to decrease variance in the Monte Carlo estimate.
    - For Lambertians, cosine-weighted hemisphere sampling is used.
