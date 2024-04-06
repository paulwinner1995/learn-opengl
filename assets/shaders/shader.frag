#version 330 core

out vec4 fragmentColor;

in vec2 texCoord;

uniform sampler2D woodBox;
uniform sampler2D smile;

void main() {
  // fragmentColor = vec4(1.0, 0.5, 0.2, 1.0);
  fragmentColor = mix(texture(woodBox, texCoord), texture(smile, texCoord), 0.2);
}
