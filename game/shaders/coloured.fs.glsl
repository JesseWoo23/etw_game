#version 330

in vec3 vcolor;

uniform vec3 fcolor;

// Output color
layout(location = 0) out vec4 out_color;

void main()
{
	out_color = vec4(vcolor * fcolor, 1.0);
}
