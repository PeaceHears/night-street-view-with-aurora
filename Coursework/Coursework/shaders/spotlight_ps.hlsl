// Light pixel shader
// Calculate diffuse lighting for a single directional light (also texturing)

Texture2D texture0 : register(t0);
SamplerState sampler0 : register(s0);

cbuffer SpotlightBuffer : register(b1)
{
    float3 position;
    float range;
    float3 direction;
    float cone;
    float3 attenuation;
    float4 ambientColour;
    float4 diffuseColour;
    float padding;
};

struct InputType
{
    float4 position : SV_POSITION;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
    float3 worldPosition : TEXCOORD1;
};

float3 calculateSpotlighting(float3 inputWorldPos, float3 normal)
{
    float3 finalColour = float3(0.0f, 0.0f, 0.0f);
    float3 lightToPixelVector = position - inputWorldPos;
    float distance = length(lightToPixelVector);
    float3 finalAmbient = diffuseColour * ambientColour;

    if (distance > range)
    {
        return float4(finalAmbient, diffuseColour.a);
    }
    
    lightToPixelVector /= distance;
    
    float howMuchLight = dot(lightToPixelVector, normal);

    if (howMuchLight > 0.0f)
    {
        finalColour += diffuseColour * diffuseColour;
        
        finalColour /= (attenuation[0] + (attenuation[1] * distance)) +
                        (attenuation[2] * (distance * distance));

        finalColour *= pow(max(dot(-lightToPixelVector, direction), 0.0f), cone);
    }
    
    finalColour = saturate(finalColour + finalAmbient);
    
    return finalColour;
}

float4 main(InputType input) : SV_Target
{
    input.normal = normalize(input.normal);

    float4 textureColour = texture0.Sample(sampler0, input.tex);
    
    float3 finalColour = calculateSpotlighting(input.worldPosition, input.normal);
    float4 colour = float4(finalColour, textureColour.a);
    
    return textureColour * colour;
}


