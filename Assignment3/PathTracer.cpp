#include "Renderer.hpp"

namespace a3 {
bool ScatterMirror(const Ray &ray, const HitRecord &hit, Vec3 &direction, Color &weight) {
    // ===== STUDENT_TASK_BEGIN: assignment3_mirror_bonus =====
    // TODO: implement the handout task.
    return false;
    // ===== STUDENT_TASK_END: assignment3_mirror_bonus =====
}

Color TracePath(const World &world, Ray ray, int max_depth, RNG &rng) {
    // ===== STUDENT_TASK_BEGIN: assignment3_trace_path =====
    Color throughput{1, 1, 1};
    for (int depth = 0; ; ++depth) {
        HitRecord hit;
        if (!world.Hit(ray, ray_epsilon, infinity, hit)) return {};

        const Material &material = *hit.material;
        if (material.kind == MaterialKind::Emissive) {
            return hit.front_face ? throughput * material.emission : Color{};
        }

        // Check for emission even after the last allowed scatter.
        if (depth >= max_depth || material.kind != MaterialKind::Diffuse) return {};

        // The Lambertian BRDF times cosine divided by the PDF leaves reflectance.
        throughput = throughput * material.reflectance;
        ray = {hit.position + ray_epsilon * hit.normal, SampleHemisphere(hit.normal, rng)};
    }
    // ===== STUDENT_TASK_END: assignment3_trace_path =====
}
} // namespace a3
