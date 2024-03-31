#version 330 core

in vec4 vertexPosition;
out vec4 fragmentColor;

void main() {
  // fragmentColor = vec4(1.0, 0.5, 0.2, 1.0);
  fragmentColor = vertexPosition;
}
