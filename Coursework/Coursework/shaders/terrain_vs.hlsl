// Light vertex shader
// Standard issue vertex shader, apply matrices, pass info to pixel shader

#define LIGHT_COUNT 10

cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
};

cbuffer LightPositionBuffer : register(b1)
{
    float4 lightPositions[LIGHT_COUNT];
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
    float3 lightPositions[LIGHT_COUNT] : TEXCOORD1;
};

OutputType main(InputType input)
{
    OutputType output;
    int i;

    input.position.w = 1.0f;

	// Calculate the position of the vertex against the world, view, and projection matrices.
    output.position = mul(input.position, worldMatrix);
    output.position = mul(output.position, viewMatrix);
    output.position = mul(output.position, projectionMatrix);

	// Store the texture coordinates for the pixel shader.
    output.tex = input.tex;

	// Calculate the normal vector against the world matrix only and normalise.
    output.normal = mul(input.normal, (float3x3) worldMatrix);
    output.normal = normalize(output.normal);

	// Calculate the position of the vertex in the world.
    float4 worldPosition = mul(input.position, worldMatrix);
	
    for (i = 0; i < LIGHT_COUNT; i++)
    {
        output.lightPositions[i] = lightPositions[i].xyz - worldPosition.xyz;
        output.lightPositions[i] = normalize(output.lightPositions[i]);
    }
	
    return output;
}