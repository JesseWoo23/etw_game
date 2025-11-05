#version 330 core

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aInstancePos;
layout (location = 3) in vec4 aInstanceColor;
layout (location = 4) in float aInstanceSize;

out vec4 ParticleColor;

uniform mat4 projection;

void main()
{
    vec2 scaledPos = aPos * aInstanceSize;
    
    vec2 finalPos = scaledPos + aInstancePos;
    
    gl_Position = projection * vec4(finalPos, 0.0, 1.0);
    
    ParticleColor = aInstanceColor;
}