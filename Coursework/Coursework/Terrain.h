#pragma once

#include "DXF.h"
#include "Constants.h"

class TerrainShader;

class Terrain : public PlaneMesh
{
public:
	Terrain(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, ID3D11ShaderResourceView* _texture);
	~Terrain();

	void render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		TerrainShader* terrainShader);
	void addImGui();

private:
	XMFLOAT3 scale;
	XMFLOAT3 position;

	XMFLOAT4 streetLampLightDiffuseColours[Coursework::Constants::STREET_LAMP_COUNT];
	XMFLOAT4 streetLampLightPositions[Coursework::Constants::STREET_LAMP_COUNT];

	ID3D11DeviceContext* deviceContext = nullptr;
	ID3D11ShaderResourceView* texture = nullptr;

	void setStreetLampLights();
};

