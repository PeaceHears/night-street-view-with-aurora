// Light pixel shader
// Calculate diffuse lighting for a single directional light (also texturing)

#define LIGHT_COUNT 10

Texture2D texture0 : register(t0);
SamplerState sampler0 : register(s0);

cbuffer LightColourBuffer : register(b0)
{
    float4 diffuseColours[LIGHT_COUNT];
};

struct InputType
{
    float4 position : SV_POSITION;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
    float3 lightPos[LIGHT_COUNT] : TEXCOORD1;
};

float4 main(InputType input) : SV_TARGET
{
    float4 textureColour;

    float multipleLightIntensity[LIGHT_COUNT];
    float4 colours[LIGHT_COUNT];
    float4 colourSum;
    float4 colour;
    int lightIndex;
    
    textureColour = texture0.Sample(sampler0, input.tex);

    for (lightIndex = 0; lightIndex < LIGHT_COUNT; lightIndex++)
    {
        multipleLightIntensity[lightIndex] = saturate(dot(input.normal, input.lightPos[lightIndex]));
        colours[lightIndex] = diffuseColours[lightIndex] * multipleLightIntensity[lightIndex];
    }
    
    colourSum = float4(0.0f, 0.0f, 0.0f, 1.0f);

    for (lightIndex = 0; lightIndex < LIGHT_COUNT; lightIndex++)
    {
        colourSum.r += colours[lightIndex].r;
        colourSum.g += colours[lightIndex].g;
        colourSum.b += colours[lightIndex].b;
    }
    
    colour = saturate(colourSum) * textureColour;
    return colour;
}


