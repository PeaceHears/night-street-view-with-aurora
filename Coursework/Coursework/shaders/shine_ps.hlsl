// Light pixel shader
// Calculate diffuse lighting for a single directional light (also texturing)

Texture2D texture0 : register(t0);
SamplerState sampler0 : register(s0);

cbuffer ShineBuffer : register(b0)
{
    float3 position;
    float3 viewPosition; // Position of the camera/viewer
    float intensity;
    float padding;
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
	// Sample the texture. Calculate light intensity and colour, return light*texture for final pixel colour.
    float4 textureColour = texture0.Sample(sampler0, input.tex);
    
    // Normalize vectors
    float3 norm = normalize(input.normal);
    float3 lightDir = normalize(position - input.worldPosition);
    float3 viewDir = normalize(viewPosition - input.worldPosition);

    // Calculate specular component
    float3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(saturate(dot(viewDir, reflectDir)), 32.0f); // Shininess factor

    // Shining effect
    float4 shine = float4(1.0f, 1.0f, 0.8f, 1.0f) * (intensity * spec); // Highlight

    return textureColour + shine; // Combine base and shining effect
}


