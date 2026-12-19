// Ad Maiorem Dei Gloriam!
#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

uniform mat4 uModel;
uniform mat4 uCamera;

out vec3 iPos;
out vec3 iNormal;

void main()
{
    gl_Position = uCamera * uModel * vec4(aPos, 1.0f);
    iPos = mat3(uModel) * aPos;
    iNormal = aNormal;
}
