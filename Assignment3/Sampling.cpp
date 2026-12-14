#include "Renderer.hpp"

namespace a3 {
Vec3 SampleHemisphere(Vec3 normal, RNG &rng) {
    // ===== STUDENT_TASK_BEGIN: assignment3_sample_hemisphere =====
    double u = rng.Uniform();
    double angle = 2 * pi * rng.Uniform();
    double radius = std::sqrt(u);

    Vec3 axis = std::abs(normal.x) < 0.9 ? Vec3{1, 0, 0} : Vec3{0, 1, 0};
    Vec3 tangent = Normalize(Cross(axis, normal));
    Vec3 bitangent = Cross(normal, tangent);
    return radius * std::cos(angle) * tangent
        + radius * std::sin(angle) * bitangent
        + std::sqrt(1 - u) * normal;
    // ===== STUDENT_TASK_END: assignment3_sample_hemisphere =====
}
} // namespace a3
