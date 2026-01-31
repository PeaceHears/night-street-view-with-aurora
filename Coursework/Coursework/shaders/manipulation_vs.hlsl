// Light vertex shader
// Standard issue vertex shader, apply matrices, pass info to pixel shader

Texture2D mTexture : register(t0);
SamplerState mSampler : register(s0);

cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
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
};

float GetHeightDisplacement(float2 uv)
{
    float offset = mTexture.SampleLevel(mSampler, uv, 0).r;
    return offset * 30.0f;
}

float3 CalculateNormal(float2 uv)
{
    float tw = 256.0f;
    float val;
    
    mTexture.GetDimensions(0, tw, tw, val);
    
    float uvOff = 1.0f / 100.0f;
    float heightN = GetHeightDisplacement(float2(uv.x, uv.y + uvOff));
    float heightS = GetHeightDisplacement(float2(uv.x, uv.y - uvOff));
    float heightE = GetHeightDisplacement(float2(uv.x + uvOff, uv.y));
    float heightW = GetHeightDisplacement(float2(uv.x - uvOff, uv.y));
    
    float worldStep = 100.0f * uvOff;
    
    float3 tan = normalize(float3(2.0f * worldStep, heightE - heightW, 0));
    float3 bitan = normalize(float3(0, heightN - heightS, 2.0f * worldStep));
    
    return cross(bitan, tan);
}

OutputType main(InputType input)
{
    OutputType output;
    
    input.position.w = 1.0f;
    output.position = input.position;
    output.position.y += GetHeightDisplacement(input.tex);
    
    output.position = mul(output.position, worldMatrix);
    output.position = mul(output.position, viewMatrix);
    output.position = mul(output.position, projectionMatrix);
	
    output.tex = input.tex;
    
    output.normal = mul(CalculateNormal(input.tex), (float3x3) worldMatrix);
    output.normal = normalize(output.normal);
    
    return output;
}