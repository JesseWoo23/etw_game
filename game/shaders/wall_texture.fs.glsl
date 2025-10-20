#version 330

uniform sampler2D sampler0;
uniform vec3 fcolor;

in vec2 texcoord;
out vec4 color;

void main()
{
    color = vec4(fcolor, 1.0) * texture(sampler0, texcoord);
}