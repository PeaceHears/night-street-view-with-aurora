// Light vertex shader
// Standard issue vertex shader, apply matrices, pass info to pixel shader

cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
};

cbuffer WaveBufferType : register(b1)
{
    float time;
    float sineFrequency;
    float sineAmplitude;
    float cosineFrequency;
    float cosineAmplitude;
    float speed;
    int isAuroraEffectsOff;
    float padding;
};

struct InputType
{
    float4 position : POSITION;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
};

struct OutputType
{
    float4 position : SV_POSITION;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
    float time : TIME;
    int isAuroraEffectsOff : IS_AURORA_EFFECTS_OFF;
};

OutputType main(InputType input)
{
    OutputType output;
    
    if (isAuroraEffectsOff == 1)
    {
        output.position = mul(input.position, worldMatrix);
        output.position = mul(output.position, viewMatrix);
        output.position = mul(output.position, projectionMatrix);
        
        output.tex = input.tex;
        output.normal = mul(input.normal, (float3x3) worldMatrix);
        output.normal = normalize(output.normal);
        
        output.isAuroraEffectsOff = isAuroraEffectsOff;

        return output;
    }
    
    input.position.y = sin(input.position.x + time);
    input.normal = float3(-cos(input.position.x + time), 1.0f, 0.0f);
    
    float sineOffset = sineAmplitude * sin(sineFrequency * input.position.x + speed * time);
    float cosineOffset = cosineAmplitude * cos(cosineFrequency * input.position.z + speed * time);
    float totalOffset = sineOffset + cosineOffset;

    float3 normalDirection = normalize(input.normal);
    float3 offset = normalDirection * totalOffset;
	
    float4 modifiedPosition = input.position;
    modifiedPosition.xyz += offset;
	
    input.position = modifiedPosition;
    
    output.position = mul(input.position, worldMatrix);
    output.position = mul(output.position, viewMatrix);
    output.position = mul(output.position, projectionMatrix);
    
    //input.tex.x += time * 0.1f;
    output.position.y += sin(output.position.x * 10.0f + time) * 0.2f; // Modify height
    
    output.tex = input.tex;
    output.normal = mul(input.normal, (float3x3) worldMatrix);
    output.normal = normalize(output.normal);
    
    output.time = time;
    
    return output;
}