#version 460 core
out vec4 FragColor;

//uniform - special keyword use to send data from cpu to gpu
//swizzling - glsl
uniform vec3 objectColor;
uniform sampler2D texSampler;
in vec3 Color;
in vec2 TexCoord;

void main()
{
    vec4 texOutput = texture(texSampler,TexCoord);
    FragColor = vec4(texOutput.rgb*objectColor,texOutput.a);
} 