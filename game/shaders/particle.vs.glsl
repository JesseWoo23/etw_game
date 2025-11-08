#version 330 core

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aInstancePos;
layout (location = 2) in vec4 aInstanceColor;
layout (location = 3) in float aInstanceSize;

out vec4 ParticleColor;

uniform mat3 projection;

void main()
{
    vec2 scaledPos = aPos * aInstanceSize;
    vec2 finalPos = scaledPos + aInstancePos;
    
    vec3 pos = projection * vec3(finalPos, 1.0);
    gl_Position = vec4(pos.xy, 0.0, 1.0);
    
    ParticleColor = aInstanceColor;
}