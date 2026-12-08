// Ad Maiorem Dei Gloriam!
#version 460 core

out vec4 FragColor;

uniform vec3 uBorderColor;

void main()
{
    FragColor = vec4(uBorderColor, 1.0);
}
