#version 330 core

out vec4 fragmentColor;

in vec2 uv;

uniform sampler2D tex0;

void main() {
  fragmentColor = texture(tex0, uv);
}
