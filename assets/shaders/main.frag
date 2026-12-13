// Ad Maiorem Dei Gloriam!
#version 460 core
in vec2 iUV;
in vec3 iNormal;
in vec3 iPos;
out vec4 FragColor;

uniform vec3 uViewerPos;

uniform vec3 uAmbientColor;
uniform float uAmbientIntensity;

struct DirectionalLight
{
    vec3 direction;
    vec3 color;
    float intensity;
};
uniform DirectionalLight uDirectionalLight;

struct PointLight 
{
    vec3 position;
    vec3 color;
    float intensity;

    float constant;
    float linear;
    float quadratic;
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

vec3 calculate_directional_light(DirectionalLight light, vec3 normal, float specular_sample)
{
    vec3 lightDir = normalize(light.direction);
    vec3 viewerDir = normalize(uViewerPos - iPos);

    float ambient = light.intensity;
    float diffuse = max(0.0f, dot(normal, -lightDir));
    float specular = pow(max(0.0f, dot(reflect(lightDir, normal), viewerDir)), uMaterial.shininess) * uMaterial.specularIntensity * specular_sample;

    return light.color * (ambient + diffuse + specular);
}

vec3 calculate_point_light(PointLight light, vec3 normal, float specular_sample)
{
    vec3 lightDir = normalize(light.position - iPos);
    vec3 viewerDir = normalize(uViewerPos - iPos);

    float lightDistance = distance(light.position, iPos);
    float attenuation = 1.0 / (light.constant + light.linear * lightDistance + light.quadratic * lightDistance * lightDistance);

    float ambient = light.intensity;
    float diffuse = max(0.0f, dot(normal, lightDir));
    float specular = pow(max(0.0f, dot(reflect(-lightDir, normal), viewerDir)), uMaterial.shininess) * uMaterial.specularIntensity * specular_sample;

    return light.color * attenuation * (ambient + diffuse + specular);
}

void main()
{
    float specularSample = float(texture(uMaterial.specular, iUV));
    vec3 normal = normalize(iNormal);
    vec3 lightDir = normalize(uPointLight.position - iPos);
    vec3 viewerDir = normalize(uViewerPos - iPos);

    vec3 globalAmbientLight = uAmbientColor * uAmbientIntensity;
    
    vec3 pointLight = calculate_point_light(uPointLight, normal, specularSample);
    vec3 directionalLight = calculate_directional_light(uDirectionalLight, normal, specularSample);

    FragColor = texture(uMaterial.albedo, iUV) * vec4(globalAmbientLight + pointLight + directionalLight, 1.0f);
}

