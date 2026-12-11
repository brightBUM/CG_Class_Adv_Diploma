#version 460 core
out vec4 FragColor;

//uniform - special keyword use to send data from cpu to gpu
//swizzling - glsl
uniform vec3 objectColor;
uniform sampler2D texSampler0;
uniform sampler2D texSampler1;
uniform float mixValue;
in vec3 Color;
in vec2 TexCoord;

void main()
{
    vec4 texOutput0 = texture(texSampler0,TexCoord);
    vec4 texOutput1 = texture(texSampler1,TexCoord);
    vec4 blendedTexture = mix(texOutput0,texOutput1,mixValue);
    FragColor = vec4(blendedTexture);
//    FragColor = vec4(1.0f);
} 