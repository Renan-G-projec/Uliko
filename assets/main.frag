// Ad Maiorem Dei Gloriam!
#version 460 core
in vec2 iUV;
in vec3 iNormal;
in vec3 iPos;
out vec4 FragColor;

uniform vec3 uViewerPos;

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

struct PointLight 
{
    vec3 position;
    vec3 color;
    float intensity;
};
uniform PointLight uPointLight;

struct Material
{
    int shininess;
};
uniform Material uMaterial;

///// okkk so we define a cut plane to transition between the 2 materials
// Then we tween the distance which would be the scalar, if the plane is passed we switch to the second material 
float distanceToPlane()
{
    return dot(normalize(plane.normal), iPos) - plane.scalar;
}

void main()
{
    vec3 lightDir = normalize(uPointLight.position - iPos);
    vec3 viewerDir = normalize(uViewerPos - iPos);

    vec3 globalAmbientLight = uAmbientColor * uAmbientIntensity;
    
    float pointLightAmbient = uPointLight.intensity;
    float pointLightDiffuse = max(0.0f, dot(normalize(iNormal), lightDir));
    float pointLightSpecular = pow(max(0.0f, dot(reflect(-lightDir, viewerDir), viewerDir)), uMaterial.shininess);
    vec3 pointLight = uPointLight.color * (pointLightAmbient + pointLightDiffuse + pointLightSpecular);

    if (distanceToPlane() > 0)
    {
        FragColor = texture(textureSlot, iUV) * vec4(globalAmbientLight + pointLight, 1.0f);
    }
    else
    {
        FragColor = texture(textureSlotSecondMaterial, iUV) * vec4(globalAmbientLight + pointLight, 1.0f);
    }
}

