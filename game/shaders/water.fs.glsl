#version 330

uniform sampler2D screen_texture;
uniform float time;
uniform float darken_screen_factor;

in vec2 texcoord;

layout(location = 0) out vec4 color;

void main()
{
    vec4 base = texture(screen_texture, texcoord);

    float d = clamp(darken_screen_factor, 0.0, 1.0);
    vec3 darkened = base.rgb * (1.0 - d);

    vec3 redTint = vec3(d * 0.4, 0.0, 0.0);

    vec3 finalColor = darkened + redTint;

    color = vec4(finalColor, base.a);
}