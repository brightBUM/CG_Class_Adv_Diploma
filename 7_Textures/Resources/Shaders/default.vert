
#version 460 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aCol;
layout (location = 2) in vec2 aTex;
out vec3 Color;
out vec2 TexCoord;

uniform mat4 model;
uniform mat4 view;
void main()
{
    Color = aCol;
    TexCoord = aTex;
    gl_Position = view*model*vec4(aPos.x, aPos.y, aPos.z, 1.0);
}