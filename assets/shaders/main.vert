// Ad Maiorem Dei Gloriam!
#version 460 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aUV;

out vec2 iUV;
out vec3 iPos;
out vec3 iNormal;

uniform mat4 uModel;
uniform mat4 uCamera;
// To add: uniform mat4 uNormal;

void main()
{
    gl_Position =  uCamera * uModel * vec4(aPos, 1.0f);
    iUV = aUV;
    iPos = vec3(uModel * vec4(aPos, 1.0f));
    iNormal = /* uNormal * */ aNormal;
}

