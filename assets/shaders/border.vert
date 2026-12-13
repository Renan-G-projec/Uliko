// Ad Maiorem Dei Gloriam!
#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aUV;


uniform mat4 uModel;
uniform mat4 uCamera;

void main()
{
    gl_Position = uCamera * uModel * vec4(aPos + normalize(aPos) * 0.02f, 1.0f) ;
}

