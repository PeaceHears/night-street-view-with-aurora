// Light pixel shader
// Calculate diffuse lighting for a single directional light (also texturing)

Texture2D texture0 : register(t0);
SamplerState sampler0 : register(s0);

cbuffer ScreenSizeBuffer : register(b0)
{
    float screenWidth;
    float screenHeight;
    int isStarEffectsOff;
    float screenSizeBufferPadding;
};

struct InputType
{
    float4 position : SV_POSITION;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
    float3 worldPosition : TEXCOORD1;
    float time : TIME;
};

float4 main(InputType input) : SV_TARGET
{
    if (isStarEffectsOff == 1)
    {
        return float4(1.0f, 1.0f, 1.0f, 1.0f);
    }
    
    float distanceFromCenter = length(input.tex - float2(0.5f, 0.5f)); // Distance from center
    float glow = smoothstep(0.4f, 0.0f, distanceFromCenter); // Radial gradient

    float twinkle = abs(sin(input.time + input.worldPosition.x * 5.0f + input.worldPosition.y * 5.0f));
    float4 colour = float4(1.0f, 1.0f, 1.0f, 1.0f) * (0.5f + 0.5f * twinkle);

    //Brightness
    float luminance = dot(colour.rgb, float3(0.2126, 0.7152, 0.0722));
    float threshold = 0.8f; // Threshold value (0.0 to 1.0)
    colour = luminance > threshold ? colour : float4(0.0f, 0.0f, 0.0f, 1.0f);
    
    //Horizontal and Vertical Blur (Gaussian Blur)
    float2 texelSize = float2(1.0f / screenWidth, 1.0f / screenHeight);
    float4 blurColour = float4(0.0f, 0.0f, 0.0f, 1.0f);

    float weights[5] = { 0.227f, 0.194f, 0.121f, 0.054f, 0.016f };
    
    for (int i = -4; i <= 4; i++)
    {
        blurColour += texture0.Sample(sampler0, input.tex + float2(i, 0) * texelSize) * weights[abs(i)];
        blurColour += texture0.Sample(sampler0, input.tex + float2(0, i) * texelSize) * weights[abs(i)];
    }
    
    //Gaussian blur
    colour *= blurColour;
    
    float bloomIntensity = 2.0f;
    float4 bloomColour = colour;
    
    //Bloom effect
    colour = colour + bloomColour * bloomIntensity;
    
    // Twinkle with glow effect
    return float4(colour.rgb + glow, 1.0f);
    
    return colour;
}