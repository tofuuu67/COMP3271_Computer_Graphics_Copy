# Assignment 3 Summary

## Cosine-weighted sampling

I used two random numbers to pick a bounce direction above the surface. Directions closer to the surface normal are more likely. The sampling density is `cos(θ)/π`, where θ is the angle from the normal. That factor cancels when calculating the bounce weight, so each bounce just multiplies the path's color weight by the surface's reflectance.

## BVH construction and intersection

The supplied builder puts a bounding box around a group of spheres and triangles. If there are more than four shapes, it looks at the centers of their individual boxes, picks the axis where those centers are spread out the most, and splits the group in half along that axis. It repeats this until each final group has four shapes or fewer. My ray-box test checks whether the ray passes through the box on all three axes at the same time. If the ray misses a group's box, the renderer can skip that whole group.

## Render comparison

Both P3 PPMs are 256 × 256 and were rendered with BVH, depth 8, and seed 3271. The 16-spp image was grainier. The 128-spp image averages eight times as many camera paths per pixel, producing smoother shading.

```powershell
xmake run -P . assignment3 --scene cornell --accel bvh --width 256 --height 256 --spp 16 --depth 8 --seed 3271 --output outputs/cornell_16.ppm
xmake run -P . assignment3 --scene cornell --accel bvh --width 256 --height 256 --spp 128 --depth 8 --seed 3271 --output outputs/cornell_128.ppm
```

## Correctness

I ran `xmake run -P . assignment3 --check` from `Assignment3`. All seven required groups passed, including primitive intersections, cosine sampling, AABB slabs, BVH structure, brute-force and BVH ray equivalence, diffuse transport, and render equivalence. 

## Performance

I configured and built from `Assignment3` with `xmake f -P . -m release -y` and `xmake -P . -y assignment3`. The benchmark ran on an AMD Ryzen 7 PRO 8840U using Microsoft Visual C++ 19.51.36257.0 (Visual Studio 2026, x64). 

```powershell
xmake run -P . assignment3 --benchmark --scene cornell_stress --rays 10000 --seed 3271
```

| Mode | Primitive tests | AABB tests | Median query time (ms) | Build time (ms) |
| --- | ---: | ---: | ---: | ---: |
| Brute force | 41,080,000 | 0 | 346.086200 | N/A |
| BVH | 70,972 | 342,282 | 12.959400 | 4.474300 |

Primitive-test reduction was `41,080,000 / 70,972 = 578.82×`. Query time speedup was `346.086200 / 12.959400 = 26.71×`.
