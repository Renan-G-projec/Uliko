// Ad Maiorem Dei Gloriam!
#version 460 core

in vec2 aTexCoords;
out vec4 FragColor;

uniform sampler2D uBlurToDraw;

void main()
{
    FragColor = texture(uBlurToDraw, aTexCoords);
}
