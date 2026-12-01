// Ad Maiorem Dei Gloriam!
#version 460 core
layout (location = 0) in vec3 aPos;

uniform mat4 uModel;
uniform mat4 uCamera;

void main()
{
    gl_Position = uCamera * uModel * vec4(aPos, 1.0f);
}

