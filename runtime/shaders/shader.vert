#version 430 core

out vec3 fragColour;

vec2 positions[] = {
    vec2(-1, -1),
    vec2(-1,  1),
    vec2( 1, -1),

    vec2(-1,  1),
    vec2( 1,  1),
    vec2( 1, -1)
};

void main() {
    vec2 pos = positions[gl_VertexID];
    gl_Position = vec4(pos, 0, 1.0);

    fragColour = vec3(pos * 0.5 + 0.5, 1);
}