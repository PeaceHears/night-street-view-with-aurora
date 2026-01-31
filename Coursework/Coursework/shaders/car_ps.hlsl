// Light pixel shader
// Calculate diffuse lighting for a single directional light (also texturing)

#define HEADLIGHT_COUNT 2

Texture2D texture0 : register(t0);
SamplerState sampler0 : register(s0);

cbuffer HeadLightBuffer : register(b0)
{
    float4 headLightColours[HEADLIGHT_COUNT]; // Color of the headlight
    float4 headLightDirections[HEADLIGHT_COUNT]; // Normalized direction of the 
    float4 headLightPositions[HEADLIGHT_COUNT]; // Headlight position in world space
    float4 headLightRanges[HEADLIGHT_COUNT]; // Maximum range of the headlight
    float4 headLightAngles[HEADLIGHT_COUNT]; // Spotlight cone angle in degrees
    float4 headLightAmbientIntensities[HEADLIGHT_COUNT]; // Ambient light intensity
    float4 headLightSpecularPowers[HEADLIGHT_COUNT]; // Specular shininess factor
};

cbuffer CameraBuffer : register(b1)
{
    float3 cameraPosition;
    float padding;
};

struct InputType
{
    float4 position : SV_POSITION;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
    float4 worldPosition : POSITION;
};

float4 main(InputType input) : SV_TARGET
{
    float4 textureColour;

    float headLightIntensity[HEADLIGHT_COUNT];
    float4 headLightLocalColours[HEADLIGHT_COUNT];
    float3 headLightLocalPositions[HEADLIGHT_COUNT];
    float4 headLightColourSum;
    float4 finalColour;
    int headLightIndex = 0;
    
    textureColour = texture0.Sample(sampler0, input.tex);
    
    for (headLightIndex = 0; headLightIndex < HEADLIGHT_COUNT; headLightIndex++)
    {
        //headLightLocalPositions[headLightIndex] = headLightPositions[headLightIndex].xyz - input.worldPosition.xyz;
        //headLightLocalPositions[headLightIndex] = normalize(headLightPositions[headLightIndex]);
        //headLightIntensity[headLightIndex] = saturate(dot(input.normal, headLightLocalPositions[headLightIndex]));
        //headLightLocalColours[headLightIndex] = headLightColours[headLightIndex] * headLightIntensity[headLightIndex];
        
        //float3 norm = normalize(input.normal);

        //float3 dirLightDir = normalize(-headLightDirections[headLightIndex]);
        //float diffDir = max(dot(norm, dirLightDir), 0.0);
        //float3 directionalDiffuse = diffDir * headLightDirections[headLightIndex];

        //float3 lightDirToPoint = normalize(headLightPositions[headLightIndex] - input.worldPosition);
        //float diffPoint = max(dot(norm, lightDirToPoint), 0.0);
        //float distance = length(headLightPositions[headLightIndex] - input.worldPosition);
        //float3 pointDiffuse = diffPoint * headLightColours[headLightIndex];

        //headLightLocalColours[headLightIndex] = float4(directionalDiffuse + pointDiffuse, 1.0f);
        
        float3 norm = normalize(input.normal);
        float3 lightDir = normalize(headLightPositions[headLightIndex] - input.worldPosition);
    
        float3 ambient = headLightAmbientIntensities[headLightIndex].x * headLightColours[headLightIndex];

        float3 spotlightDir = normalize(-headLightDirections[headLightIndex]); // Reverse light direction
        float theta = dot(lightDir, spotlightDir);
        float spotCutoff = cos(radians(headLightAngles[headLightIndex].x)); // Convert angle to radians

        float spotlightEffect = smoothstep(spotCutoff, spotCutoff - 0.05f, theta);

        float diff = max(dot(norm, lightDir), 0.0f);
        float3 diffuse = diff * headLightColours[headLightIndex] * spotlightEffect;

        float3 viewDir = normalize(float4(cameraPosition, 1.0f) - input.worldPosition);
        float3 reflectDir = reflect(-lightDir, norm);
        float spec = pow(max(dot(viewDir, reflectDir), 0.0), headLightSpecularPowers[headLightIndex].x);
        float3 specular = spec * headLightColours[headLightIndex] * spotlightEffect;

        float distance = length(headLightPositions[headLightIndex] - input.worldPosition);
        float attenuation = saturate(1.0f - (distance / headLightRanges[headLightIndex].x));

        headLightLocalColours[headLightIndex] = float4(ambient + (diffuse + specular) * attenuation, 1.0f);
    }
    
    headLightColourSum = float4(0.0f, 0.0f, 0.0f, 1.0f);

    for (headLightIndex = 0; headLightIndex < HEADLIGHT_COUNT; headLightIndex++)
    {
        headLightColourSum.r += headLightLocalColours[headLightIndex].r;
        headLightColourSum.g += headLightLocalColours[headLightIndex].g;
        headLightColourSum.b += headLightLocalColours[headLightIndex].b;
    }

    finalColour = saturate(headLightColourSum) * textureColour;
    return finalColour;
}


