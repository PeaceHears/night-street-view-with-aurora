// Light pixel shader
// Calculate diffuse lighting for a single directional light (also texturing)

Texture2D texture0 : register(t0);
SamplerState sampler0 : register(s0);

struct InputType
{
    float4 position : SV_POSITION;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
    float time : TIME;
    int isAuroraEffectsOff : IS_AURORA_EFFECTS_OFF;
};

float4 main(InputType input) : SV_TARGET
{    
    float4 textureColour = texture0.Sample(sampler0, input.tex);
    
    if (input.isAuroraEffectsOff == 1)
    {
        return textureColour;
    }
    
    // Add color animation
    float glow = sin(input.tex.y * 10.0f + input.time) * 0.5f + 0.5f; // Oscillate brightness
    textureColour.rgb *= glow;

    return textureColour;
}