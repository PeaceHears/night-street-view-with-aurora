// Light pixel shader
// Calculate diffuse lighting for a single directional light (also texturing)

Texture2D texture0 : register(t0);
SamplerState sampler0 : register(s0);

cbuffer LightBuffer : register(b0)
{
    float4 colour;
    float3 position;
    float intensity;
    float range;
    float3 padding;
};

struct InputType
{
    float4 position : SV_POSITION;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
    float3 worldPosition : TEXCOORD1;
};

float4 main(InputType input) : SV_TARGET
{
    // Calculate distance from the light to the current fragment
    float3 lightDir = position - input.worldPosition;
    float distance = length(lightDir);
    lightDir = normalize(lightDir);

    // Attenuation based on distance and range
    float attenuation = saturate(1.0 - (distance / range));

    // Calculate diffuse lighting
    float3 normal = normalize(input.normal);
    float diffuse = saturate(dot(normal, lightDir));

    // Combine light color with diffuse and attenuation
    float3 lightEffect = colour * diffuse * attenuation * intensity;

    // Combine with texture color
    float4 baseColour = texture0.Sample(sampler0, input.tex);
    return float4(baseColour.rgb * lightEffect, baseColour.a);
}


