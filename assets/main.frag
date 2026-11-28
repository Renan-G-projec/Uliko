// Ad Maiorem Dei Gloriam!
#version 460 core
in vec2 iUV;
out vec4 FragColor;

uniform sampler2D textureSlot;

void main()
{
    FragColor = texture(textureSlot, iUV);
}

