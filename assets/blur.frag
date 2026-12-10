// Ad Maiorem Dei Gloriam!
#version 460 core

in vec2 aTexCoords;
out vec4 FragColor;

uniform vec3 uColor;
uniform sampler2D uMaskTexture;
uniform sampler2D uPreviousBlur;
uniform bool uIsFirstPass;
uniform bool uIsHorizontal;

float calculate_between(vec2 position, float measureStep, sampler2D textureToPick)
{
    if (uIsHorizontal) 
    {
         if (position.x - measureStep < 0.0f || position.x + measureStep > 1.0f) return texture(textureToPick, position).a;

         return (texture(textureToPick, vec2(position.x + measureStep, position.y)).a + texture(textureToPick, vec2(position.x - measureStep, position.y)).a) / 2.0f;
    }
    // Vertical...
    if (position.y - measureStep < 0.0f || position.y + measureStep > 1.0f) return texture(textureToPick, position).a;

    return (texture(textureToPick, vec2(position.x, position.y + measureStep)).a + texture(textureToPick, vec2(position.x, position.y - measureStep)).a) * 0.5f;
}

void main()
{
    float uStep = 0.01f; // u because i will take this to a uniform
    float intensity = 0.0f;

    if (uIsFirstPass)
    {
        intensity = calculate_between(aTexCoords, uStep, uMaskTexture);
        FragColor = texture(uMaskTexture, aTexCoords) * vec4(uColor, intensity);
    }
    else
    {
        intensity = calculate_between(aTexCoords, uStep, uPreviousBlur);
        FragColor = texture(uPreviousBlur, aTexCoords) * vec4(uColor, intensity);
    }

}
