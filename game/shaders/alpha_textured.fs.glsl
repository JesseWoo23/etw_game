#version 330

// From vertex shader
in vec2 texcoord;

// Application data
uniform sampler2D sampler0;
uniform vec3 fcolor;
uniform float falpha;

// Output color
layout(location = 0) out vec4 color;

void main()
{
	vec4 tex_color = texture(sampler0, vec2(texcoord.x, texcoord.y));
	color = vec4(fcolor * tex_color.rgb, tex_color.a * falpha);
}
