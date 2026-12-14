#include "Renderer.hpp"

namespace a3 {
bool Sphere::Hit(const Ray &ray, double t_min, double t_max, HitRecord &hit) const {
    // ===== STUDENT_TASK_BEGIN: assignment3_sphere_hit =====
    Vec3 offset = ray.origin - center;
    double a = Dot(ray.direction, ray.direction);
    if (a == 0 || radius <= 0) return false;

    double half_b = Dot(offset, ray.direction);
    double c = Dot(offset, offset) - radius * radius;
    double discriminant = half_b * half_b - a * c;
    if (discriminant < 0) return false;

    double root = std::sqrt(discriminant);
    double t = (-half_b - root) / a;
    if (t < t_min || t > t_max) {
        t = (-half_b + root) / a;
        if (t < t_min || t > t_max) return false;
    }

    SetHit(ray, t, Normalize(ray.At(t) - center), hit);
    return true;
    // ===== STUDENT_TASK_END: assignment3_sphere_hit =====
}

bool Triangle::Hit(const Ray &ray, double t_min, double t_max, HitRecord &hit) const {
    // ===== STUDENT_TASK_BEGIN: assignment3_triangle_hit =====
    Vec3 edge1 = b - a;
    Vec3 edge2 = c - a;
    Vec3 outward = Cross(edge1, edge2);
    Vec3 p = Cross(ray.direction, edge2);
    double determinant = Dot(edge1, p);
    if (determinant == 0 || Dot(outward, outward) == 0) return false;

    Vec3 offset = ray.origin - a;
    double u = Dot(offset, p) / determinant;
    if (u < 0 || u > 1) return false;

    Vec3 q = Cross(offset, edge1);
    double v = Dot(ray.direction, q) / determinant;
    if (v < 0 || u + v > 1) return false;

    double t = Dot(edge2, q) / determinant;
    if (t < t_min || t > t_max) return false;

    SetHit(ray, t, Normalize(outward), hit);
    return true;
    // ===== STUDENT_TASK_END: assignment3_triangle_hit =====
}
} // namespace a3
