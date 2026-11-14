#version 330 core

in vec2 v_uv;
in vec3 v_world_normal;
in vec3 v_world_position;

uniform sampler2D u_texture;
uniform vec3 u_base_color;
uniform vec3 u_light_pos;
uniform vec3 u_camera_pos;
uniform float u_shininess;

out vec4 fragment_color;

void main() {
    // ===== STUDENT_TASK_BEGIN: assignment2_texture_fragment_shader =====
    vec3 diffuse_color = texture(u_texture, v_uv).rgb * u_base_color;
    vec3 N = normalize(v_world_normal);
    vec3 L = normalize(u_light_pos - v_world_position);
    vec3 V = normalize(u_camera_pos - v_world_position);
    vec3 H = normalize(L + V);
    float diffuse = max(dot(N, L), 0.0);
    float specular = 0.0;
    if (diffuse > 0.0) {
        specular = pow(max(dot(N, H), 0.0), u_shininess);
    }
    vec3 color = 0.15 * diffuse_color + 0.75 * diffuse_color * diffuse
               + vec3(0.55 * specular);
    fragment_color = vec4(color, 1.0);
    // ===== STUDENT_TASK_END: assignment2_texture_fragment_shader =====
}
