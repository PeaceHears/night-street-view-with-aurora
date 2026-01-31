// Tessellation hull shader
// Prepares control points for tessellation

#define NUM_CONTROL_POINTS 3

cbuffer TessellationBuffer : register(b0)
{
    float tessellationAmount;
    float3 padding;
};

struct InputType
{
    float3 position : POSITION;
    float2 tex : TEXCOORD0;
    float4 colour : COLOUR;
};

struct ConstantOutputType
{
    float edges[3] : SV_TessFactor;
    float inside : SV_InsideTessFactor;
};

struct OutputType
{
    float3 position : POSITION;
    float2 tex : TEXCOORD0;
    float4 colour : COLOUR;
};

ConstantOutputType ColorPatchConstantFunction(InputPatch<InputType, NUM_CONTROL_POINTS> inputPatch,
    uint patchId : SV_PrimitiveID)
{
    ConstantOutputType output;

    // Set the tessellation factors for the three edges of the triangle.
    output.edges[0] = tessellationAmount;
    output.edges[1] = tessellationAmount;
    output.edges[2] = tessellationAmount;

    // Set the tessellation factor for tessallating inside the triangle.
    output.inside = tessellationAmount;

    return output;
}

[domain("tri")]
[partitioning("integer")]
[outputtopology("triangle_cw")]
[outputcontrolpoints(NUM_CONTROL_POINTS)]
[patchconstantfunc("ColorPatchConstantFunction")]
OutputType main(InputPatch<InputType, NUM_CONTROL_POINTS> inputPatch,
	uint pointId : SV_OutputControlPointID,
	uint patchID : SV_PrimitiveID )
{
    OutputType output;

    // Set the position for this control point as the output position.
    output.position = inputPatch[pointId].position;

    output.tex = inputPatch[pointId].tex;
    
    // Set the input color as the output color.
    output.colour = inputPatch[pointId].colour;

    return output;
}
