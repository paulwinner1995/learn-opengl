#version 330 core

out vec4 fragmentColor;

in vec2 texCoord;

uniform sampler2D tex0;
uniform sampler2D tex1;

void main() {
  // fragmentColor = vec4(1.0, 0.5, 0.2, 1.0);
  fragmentColor = mix(texture(tex0, texCoord), texture(tex1, vec2(-texCoord.x, texCoord.y)), 0.2);
  // fragmentColor = texture(tex0, texCoord);
}
