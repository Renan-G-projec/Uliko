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

vec3 calculate_point_light(vec3 light_position, vec3 light_color, float light_ambient)
{
    vec3 normal = normalize(iNormal);
    vec3 lightDir = normalize(light_position - iPos);
    vec3 viewerDir = normalize(uViewerPos - iPos);

    float textureContribution = float(texture(uMaterial.specular, iUV));

    float ambient = light_ambient;
    float diffuse = max(0.0f, dot(normal, lightDir));
    float specular = pow(max(0.0f, dot(reflect(-lightDir, normal), viewerDir)), uMaterial.shininess) * uMaterial.specularIntensity * textureContribution;

    return light_color * (ambient + diffuse + specular);
}

void main()
{
    vec3 normal = normalize(iNormal);
    vec3 lightDir = normalize(uPointLight.position - iPos);
    vec3 viewerDir = normalize(uViewerPos - iPos);

    vec3 globalAmbientLight = uAmbientColor * uAmbientIntensity;
    
    vec3 pointLight = calculate_point_light(uPointLight.position, uPointLight.color, uPointLight.intensity);

    FragColor = texture(uMaterial.albedo, iUV) * vec4(globalAmbientLight + pointLight, 1.0f);
}

