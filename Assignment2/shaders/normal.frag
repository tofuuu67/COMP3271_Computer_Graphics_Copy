#version 330 core

in vec3 v_world_normal;
out vec4 fragment_color;

void main() {
    // ===== STUDENT_TASK_BEGIN: assignment2_normal_fragment_shader =====
    vec3 N = normalize(v_world_normal);
    fragment_color = vec4(N * 0.5 + 0.5, 1.0);
    // ===== STUDENT_TASK_END: assignment2_normal_fragment_shader =====
}
