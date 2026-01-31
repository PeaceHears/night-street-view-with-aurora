// Light pixel shader
// Calculate diffuse lighting for a single directional light (also texturing)

Texture2D texture0 : register(t0);
SamplerState sampler0 : register(s0);

cbuffer LightBuffer : register(b0)
{
    float4 diffuseColour;
    float3 lightDirection;
    float padding;
};

struct InputType
{
    float4 position : SV_POSITION;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
};

// Calculate lighting intensity based on direction and normal. Combine with light colour.
float4 calculateLighting(float3 lightDirection, float3 normal, float4 diffuse)
{
    float intensity = saturate(dot(normal, lightDirection));
    float4 colour = saturate(diffuse * intensity);
    return colour;
}

float GetHeightDisplacement(float2 uv)
{
    float offset = texture0.SampleLevel(sampler0, uv, 0).r;
    return offset * 30.0f;
}

void SetHeights(float2 uv, float uvOff,
                out float heightNorth, out float heightSouth, out float heightEast, out float heightWest, out float height)
{
    heightNorth = GetHeightDisplacement(float2(uv.x, uv.y + uvOff));
    heightSouth = GetHeightDisplacement(float2(uv.x, uv.y - uvOff));
    heightEast = GetHeightDisplacement(float2(uv.x + uvOff, uv.y));
    heightWest = GetHeightDisplacement(float2(uv.x - uvOff, uv.y));
    height = GetHeightDisplacement(uv);
}

void SetNormals(float3 tan1, float3 tan2, float3 bi1, float3 bi2,
                out float3 normal1, out float3 normal2, out float3 normal3, out float3 normal4)
{
    normal1 = normalize(cross(tan1, bi2));
    normal2 = normalize(cross(bi2, tan2));
    normal3 = normalize(cross(tan2, bi1));
    normal4 = normalize(cross(bi1, tan1));
}

float3 CalculateNormal(float2 uv)
{
    float tw = 256.0f;
    float numberOfLevels;
    
    texture0.GetDimensions(0, tw, tw, numberOfLevels);
    
    float uvOff = 3.0f / tw;
    float worldStep = 100.0f * uvOff;
    
    float heightNorth;
    float heightSouth;
    float heightEast;
    float heightWest;
    float height;
    
    SetHeights(uv, uvOff, heightNorth, heightSouth, heightEast, heightWest, height);
    
    float3 tan1 = normalize(float3(1.0f * worldStep, heightEast - height, 0));
    float3 tan2 = normalize(float3(-1.0f * worldStep, heightWest - height, 0));
    float3 bi1 = normalize(float3(0, heightNorth - height, 1.0f * worldStep));
    float3 bi2 = normalize(float3(0, heightSouth - height, -1.0f * worldStep));
    
    float3 normal1;
    float3 normal2;
    float3 normal3;
    float3 normal4;
    
    SetNormals(tan1, tan2, bi1, bi2, normal1, normal2, normal3, normal4);

    return (normal1 + normal2 + normal3 + normal4) * 0.25f;
    
    float3 tan = normalize(float3(2.0f * worldStep, heightEast - heightWest, 0));
    float3 bitan = normalize(float3(0, heightNorth - heightSouth, 2.0f * worldStep));
    
    return cross(bitan, tan);
}

float4 main(InputType input) : SV_TARGET
{
    float4 textureColour;
    float4 lightColour;

    textureColour = texture0.Sample(sampler0, input.tex);
    
    float3 newNormal = CalculateNormal(input.tex);
    float3 vertexNormal = input.normal;
    
    float doVertex = 1.0f;
    
    newNormal = lerp(vertexNormal, newNormal, doVertex);
    lightColour = calculateLighting(-lightDirection, newNormal, diffuseColour);

    return lightColour * textureColour;
}



