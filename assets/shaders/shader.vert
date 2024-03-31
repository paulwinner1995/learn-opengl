#version 330 core

layout(location = 0) in vec3 position;

uniform float hShift;

void main() {
    gl_Position = vec4(position.x + hShift, position.y, position.z, 1.0);
}
