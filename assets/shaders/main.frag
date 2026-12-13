// Ad Maiorem Dei Gloriam!
#version 460 core
in vec2 iUV;
in vec3 iNormal;
in vec3 iPos;
out vec4 FragColor;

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
uniform Material uMaterial;

void main()
{
    vec3 lightDir = normalize(uPointLight.position - iPos);
    vec3 viewerDir = normalize(uViewerPos - iPos);

    vec3 globalAmbientLight = uAmbientColor * uAmbientIntensity;
    
    float pointLightAmbient = uPointLight.intensity;
    float pointLightDiffuse = max(0.0f, dot(normalize(iNormal), lightDir));
    float pointLightSpecular = pow(max(0.0f, dot(reflect(-lightDir, normalize(iNormal)), viewerDir)), uMaterial.shininess) * uMaterial.specularIntensity * float(texture(uMaterial.specular, iUV));
    vec3 pointLight = uPointLight.color * (pointLightAmbient + pointLightDiffuse + pointLightSpecular);

    FragColor = texture(uMaterial.albedo, iUV) * vec4(globalAmbientLight + pointLight, 1.0f);
}

