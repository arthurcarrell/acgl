#version 330 core

layout (location = 0) in vec3 a_pos;
layout (location = 1) in vec4 a_color;

uniform mat4 u_mat;
out vec4 v_color;

float near = 0.1;
float far = 1.0;

float get_linear_depth(float depth) {
  float z = depth * 2.0 - 1.0;
  return (2.0 * near * far) / (far + near - z * (far - near));
}

void main(){
  gl_Position = u_mat * vec4(a_pos, 1.0);
  float depth = get_linear_depth(a_pos.z) / far;
  //v_color = vec4(vec3(depth), 1.0);
  v_color = a_color;
}
