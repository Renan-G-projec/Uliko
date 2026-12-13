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

uniform vec3 uMaterialOverlayColor;
uniform float uMaterialOverlayColorIntesity;

uniform vec3 uTransitionBorderColor;
uniform float uTransitionBorderSize;

void main()
{
    vec3 lightDir = normalize(uPointLight.position - iPos);
    vec3 viewerDir = normalize(uViewerPos - iPos);

    vec3 globalAmbientLight = uAmbientColor * uAmbientIntensity;

    vec3 planeNormal = normalize(uPlane.normal);

    vec3 virtualXAxis = normalize(cross(
        abs(planeNormal.z) < 0.99
            ? vec3(0.0, 0.0, 1.0)
            : vec3(0.0, 1.0, 0.0),
        planeNormal
    ));

    vec3 virtualYAxis = normalize(cross(planeNormal, virtualXAxis));
    vec3 posOnPlane = iPos - uPlane.normal * distanceToPlane();

    float xCoord = dot(posOnPlane, virtualXAxis);
    float yCoord = dot(posOnPlane, virtualYAxis);

    float wavePhase1 = xCoord * 30.0 + 4.0 * uTime;
    float wavePhase2 = yCoord * 30.0 + 2.0 * uTime;
    float waveContribution = sin(wavePhase1 + wavePhase2) * 0.02;

    float distanceContribution = distanceToPlane();

    if (distanceContribution + waveContribution - uTransitionBorderSize > 0) // OLD MATERIAL
    {
        float pointLightAmbient = uPointLight.intensity;
        float pointLightDiffuse = max(0.0f, dot(normalize(iNormal), lightDir));
        float pointLightSpecular = pow(max(0.0f, dot(reflect(-lightDir, normalize(iNormal)), viewerDir)), uOldMaterial.shininess) * uOldMaterial.specularIntensity * float(texture(uOldMaterial.specular, iUV));
        vec3 pointLight = uPointLight.color * (pointLightAmbient + pointLightDiffuse + pointLightSpecular);

        FragColor = texture(uOldMaterial.albedo, iUV) * vec4(globalAmbientLight + pointLight, 1.0f) + vec4(uMaterialOverlayColor * uMaterialOverlayColorIntesity, 1.0);
    }
    else if (distanceContribution + waveContribution > 0) // Boder 
    {
        FragColor = vec4(uTransitionBorderColor, 1.0f);
    }
    else // NEW MATERIAL
    {
        float pointLightAmbient = uPointLight.intensity;
        float pointLightDiffuse = max(0.0f, dot(normalize(iNormal), lightDir));
        float pointLightSpecular = pow(max(0.0f, dot(reflect(-lightDir, normalize(iNormal)), viewerDir)), uNewMaterial.shininess) * uNewMaterial.specularIntensity * float(texture(uNewMaterial.specular, iUV));
        vec3 pointLight = uPointLight.color * (pointLightAmbient + pointLightDiffuse + pointLightSpecular);

        FragColor = texture(uNewMaterial.albedo, iUV) * vec4(globalAmbientLight + pointLight, 1.0f) + vec4(uMaterialOverlayColor * uMaterialOverlayColorIntesity, 1.0);
    }
}


