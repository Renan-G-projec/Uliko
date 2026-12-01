// Ad Maiorem Dei Gloriam!
#version 460 core
in vec2 iUV;
in vec3 iPos;
out vec4 FragColor;

uniform sampler2D textureSlot;
uniform sampler2D textureSlotSecondMaterial;

struct Plane 
{
    vec3 normal;
    float scalar; 
};
uniform Plane plane;

///// okkk so we define a cut plane to transition between the 2 materials
// Then we tween the distance which would be the scalar, if the plane is passed we switch to the second material 
float distanceToPlane()
{
    return dot(normalize(plane.normal), iPos) - plane.scalar;
}

void main()
{
    if (distanceToPlane() > 0)
    {
        FragColor = texture(textureSlot, iUV);
    }
    else
    {
        FragColor = texture(textureSlotSecondMaterial, iUV);
    }
}

