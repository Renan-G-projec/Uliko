// Ad Maiorem Dei Gloriam!
#version 460 core
in vec2 iUV;
in vec3 iPos;
out vec4 FragColor;

uniform vec3 uAmbientColor;
uniform float uAmbientIntensity;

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
    vec3 globalAmbientLight = uAmbientColor * uAmbientIntensity;

    if (distanceToPlane() > 0)
    {
        FragColor = texture(textureSlot, iUV) * vec4(globalAmbientLight, 1.0f);
    }
    else
    {
        FragColor = texture(textureSlotSecondMaterial, iUV) * vec4(globalAmbientLight, 1.0f);
    }
}

