// Ad Maiorem Dei Gloriam!
#version 460 core

in vec2 aTexCoords;
out vec4 FragColor;

uniform vec4 uColor;
uniform float uStep;
uniform sampler2D uMaskTexture;
uniform sampler2D uPreviousBlur;
uniform bool uIsFirstPass;
uniform bool uIsHorizontal;

float sample_alpha(sampler2D sampler, vec2 position)
{
    return (texture(sampler, position).a);
}

float gausian_blur(vec2 position, float measureStep, sampler2D textureToPick)
{
    float result = 0.0f;

    if (uIsHorizontal) 
    {
         if (position.x - measureStep * 2 < 0.0f || position.x + measureStep * 2 > 1.0f) return texture(textureToPick, position).a;

         result += sample_alpha(textureToPick, vec2(position.x - measureStep * 2, position.y)) * (1.0f / 16.0f);
         result += sample_alpha(textureToPick, vec2(position.x - measureStep, position.y)) * (1.0f / 8.0f);
         result += sample_alpha(textureToPick, vec2(position.x, position.y)) * (1.0f / 2.0f);
         result += sample_alpha(textureToPick, vec2(position.x + measureStep, position.y)) * (1.0f / 8.0f);
         result += sample_alpha(textureToPick, vec2(position.x + measureStep * 2, position.y)) * (1.0f / 16.0f);
    }
    else
    {
        if (position.y - measureStep * 2 < 0.0f || position.y + measureStep * 2 > 1.0f) return texture(textureToPick, position).a;

         result += sample_alpha(textureToPick, vec2(position.x, position.y - measureStep * 2)) * (1.0f / 16.0f);
         result += sample_alpha(textureToPick, vec2(position.x, position.y - measureStep)) * (1.0f / 8.0f);
         result += sample_alpha(textureToPick, vec2(position.x, position.y)) * (1.0f / 2.0f);
         result += sample_alpha(textureToPick, vec2(position.x, position.y + measureStep)) * (1.0f / 8.0f);
         result += sample_alpha(textureToPick, vec2(position.x, position.y + measureStep * 2)) * (1.0f / 16.0f); 
    }

    return result;
}

void main()
{
    float intensity = 0.0f;

    if (uIsFirstPass)
    {
        intensity = gausian_blur(aTexCoords, uStep, uMaskTexture);
        FragColor = texture(uMaskTexture, aTexCoords) + vec4(uColor.rgb * uColor.a * intensity, uColor.a * intensity);
    }
    else
    {
        intensity = gausian_blur(aTexCoords, uStep, uPreviousBlur);
        FragColor = texture(uPreviousBlur, aTexCoords) + vec4(uColor.rgb * uColor.a * intensity, uColor.a * intensity);
    }

}
