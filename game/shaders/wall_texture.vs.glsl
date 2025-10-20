#version 330

uniform mat3 transform;
uniform mat3 projection;
uniform vec2 tile_scale; // Object's scale

in vec3 in_position;
in vec2 in_texcoord;

out vec2 texcoord;

void main()
{
    texcoord = in_texcoord * tile_scale; // Scale texture coordinates
    vec3 pos = projection * transform * vec3(in_position.xy, 1.0);
    gl_Position = vec4(pos.xy, in_position.z, 1.0);
}