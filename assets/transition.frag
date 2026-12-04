// Ad Maiorem Dei Gloriam!
#version 460 core

in vec2 iUV;
in vec3 iNormal;
in vec3 iPos;
out vec4 FragColor;

struct Plane 
{
    vec3 normal;
    float scalar; 
};
uniform Plane uPlane;


///// okkk so we define a cut plane to transition between the 2 materials
// Then we tween the distance which would be the scalar, if the plane is passed we switch to the second material 

float distanceToPlane()
{
    return dot(normalize(uPlane.normal), iPos) - uPlane.scalar;
}
uniform vec3 uViewerPos;

uniform vec3 uAmbientColor;
uniform float uAmbientIntensity;

struct PointLight 
{
    vec3 position;
    vec3 color;
    float intensity;
};
uniform PointLight uPointLight;

struct Material
{
    sampler2D albedo;
    sampler2D specular;
    float specularIntensity;
    float shininess;
};
uniform Material uOldMaterial;
uniform Material uNewMaterial;
uniform float uTime;

void main()
{
    vec3 lightDir = normalize(uPointLight.position - iPos);
    vec3 viewerDir = normalize(uViewerPos - iPos);

    vec3 globalAmbientLight = uAmbientColor * uAmbientIntensity;

    vec3 posOnPlane = iPos - uPlane.normal * dot(iPos, uPlane.normal);
    
    float wavePhase1 = posOnPlane.x * 40.0 + 4.0 * uTime;
    float wavePhase2 = posOnPlane.y * 30.0 + 2.0 * uTime;
    float wavePhase3 = posOnPlane.z * 35.0 + 3.0 * uTime;
    float waveContribution = sin(wavePhase1 + wavePhase2 + wavePhase3) * 0.02;

    if (distanceToPlane() + waveContribution < 0) // OLD MATERIAL
    {
        float pointLightAmbient = uPointLight.intensity;
        float pointLightDiffuse = max(0.0f, dot(normalize(iNormal), lightDir));
        float pointLightSpecular = pow(max(0.0f, dot(reflect(-lightDir, normalize(iNormal)), viewerDir)), uOldMaterial.shininess) * uOldMaterial.specularIntensity * float(texture(uOldMaterial.specular, iUV));
        vec3 pointLight = uPointLight.color * (pointLightAmbient + pointLightDiffuse + pointLightSpecular);

        FragColor = texture(uOldMaterial.albedo, iUV) * vec4(globalAmbientLight + pointLight, 1.0f);
    }
    else // NEW MATERIAL
    {
        float pointLightAmbient = uPointLight.intensity;
        float pointLightDiffuse = max(0.0f, dot(normalize(iNormal), lightDir));
        float pointLightSpecular = pow(max(0.0f, dot(reflect(-lightDir, normalize(iNormal)), viewerDir)), uNewMaterial.shininess) * uNewMaterial.specularIntensity * float(texture(uNewMaterial.specular, iUV));
        vec3 pointLight = uPointLight.color * (pointLightAmbient + pointLightDiffuse + pointLightSpecular);

        FragColor = texture(uNewMaterial.albedo, iUV) * vec4(globalAmbientLight + pointLight, 1.0f);
    }

}


