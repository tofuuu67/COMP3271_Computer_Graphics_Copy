#version 330 core

layout(location = 0) in vec3 a_position;
layout(location = 1) in vec3 a_normal;

uniform mat4 u_model;
uniform mat4 u_view;
uniform mat4 u_projection;

out vec3 v_world_normal;

void main() {
    // ===== STUDENT_TASK_BEGIN: assignment2_normal_vertex_shader =====
    gl_Position = u_projection * u_view * u_model * vec4(a_position, 1.0);
    v_world_normal = normalize(mat3(transpose(inverse(u_model))) * a_normal);
    // ===== STUDENT_TASK_END: assignment2_normal_vertex_shader =====
}
