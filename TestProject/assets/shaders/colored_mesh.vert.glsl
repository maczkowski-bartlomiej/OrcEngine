#version 460 core

layout (location = 0) in vec3 a_position;
layout (location = 1) in vec4 a_color;

uniform mat4 u_viewProjectionMatrix;
uniform mat3 u_transform;

out vec4 v_color;

void main()
{
	v_color = a_color;

	vec2 position = (u_transform * vec3(a_position.xy, 1.0)).xy;
	gl_Position = u_viewProjectionMatrix * vec4(position, a_position.z, 1.0);
}
