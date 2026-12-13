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

vec3 calculate_direcitonal_light(vec3 light_direction, vec3 light_color, float light_ambient, vec3 normal, float specular_sample, Material material)
{
    vec3 lightDir = normalize(light_direction);
    vec3 viewerDir = normalize(uViewerPos - iPos);

    float ambient = light_ambient;
    float diffuse = max(0.0f, dot(normal, -light_direction));
    float specular = pow(max(0.0f, dot(reflect(-lightDir, normal), viewerDir)), material.shininess) * material.specularIntensity * specular_sample;

    return light_color * (ambient + diffuse + specular);
};

vec3 calculate_point_light(vec3 light_position, vec3 light_color, float light_ambient, vec3 normal, float specular_sample, Material material)
{
    vec3 lightDir = normalize(light_position - iPos);
    vec3 viewerDir = normalize(uViewerPos - iPos);

    float ambient = light_ambient;
    float diffuse = max(0.0f, dot(normal, lightDir));
    float specular = pow(max(0.0f, dot(reflect(-lightDir, normal), viewerDir)), material.shininess) * material.specularIntensity * specular_sample;

    return light_color * (ambient + diffuse + specular);
}

uniform Material uOldMaterial;
uniform Material uNewMaterial;
uniform float uTime;

uniform vec3 uMaterialOverlayColor;
uniform float uMaterialOverlayColorIntesity;

uniform vec3 uTransitionBorderColor;
uniform float uTransitionBorderSize;

void main()
{
    vec3 normal = normalize(iNormal);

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
        float specularSample = float(texture(uOldMaterial.specular, iUV));
        vec3 pointLight = calculate_point_light(uPointLight.position, uPointLight.color, uPointLight.intensity, normal, specularSample, uOldMaterial);
        vec3 directionalLight = calculate_direcitonal_light(uDirectionalLight.direction, uDirectionalLight.color, uDirectionalLight.intensity, normal, specularSample, uOldMaterial);

        FragColor = texture(uOldMaterial.albedo, iUV) * vec4(globalAmbientLight + pointLight + directionalLight, 1.0f) + vec4(uMaterialOverlayColor * uMaterialOverlayColorIntesity, 1.0);
    }
    else if (distanceContribution + waveContribution > 0) // Boder 
    {
        FragColor = vec4(uTransitionBorderColor, 1.0f);
    }
    else // NEW MATERIAL
    {
        float specularSample = float(texture(uNewMaterial.specular, iUV));
        vec3 pointLight = calculate_point_light(uPointLight.position, uPointLight.color, uPointLight.intensity, normal, specularSample, uNewMaterial);
        vec3 directionalLight = calculate_direcitonal_light(uDirectionalLight.direction, uDirectionalLight.color, uDirectionalLight.intensity, normal, specularSample, uNewMaterial);

        FragColor = texture(uNewMaterial.albedo, iUV) * vec4(globalAmbientLight + pointLight + directionalLight, 1.0f) + vec4(uMaterialOverlayColor * uMaterialOverlayColorIntesity, 1.0);
    }
}


