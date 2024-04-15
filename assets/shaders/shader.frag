#version 330 core

out vec4 fragmentColor;

in vec2 texCoord;

uniform sampler2D tex0;
uniform sampler2D tex1;
uniform float mixParam;

void main() {
  fragmentColor = mix(texture(tex0, texCoord), texture(tex1, vec2(-texCoord.x, texCoord.y)), mixParam);
}
