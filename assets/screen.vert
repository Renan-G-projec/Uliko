// Ad Maiorem Dei Gloraim!
#version 460 core

layout (location = 0) in vec2 aPos;

out vec2 aTexCoords;

void main()
{
    gl_Position = vec4(aPos, 0.0f, 1.0f);
    aTexCoords = vec2((aPos.x + 1.0f) * 0.5f, (aPos.y + 1.0f) * 0.5f);
}

