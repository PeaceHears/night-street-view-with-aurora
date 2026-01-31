#include "Terrain.h"
#include "D3D.h"
#include "TerrainShader.h"

Terrain::Terrain(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, ID3D11ShaderResourceView* _texture) :
	PlaneMesh(_device, _deviceContext)
{
	scale = XMFLOAT3(2.0f, 500.0f, 1.0f);
	position = XMFLOAT3(-100.0f, -5.1f, 0.0f);

	deviceContext = _deviceContext;
	texture = _texture;

	setStreetLampLights();
}

Terrain::~Terrain()
{

}

void Terrain::setStreetLampLights()
{
	float x = -4.5f;
	float z = 8.0f;

	for (int i = 0; i < Coursework::Constants::STREET_LAMP_COUNT; i++)
	{
		streetLampLightDiffuseColours[i] = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
		streetLampLightPositions[i] = XMFLOAT4(x, -4.5f, z, 1.0f);

		z += 10.0f;

		const bool isHalf = i == Coursework::Constants::STREET_LAMP_COUNT / 2 - 1;
		const bool isLast = i == Coursework::Constants::STREET_LAMP_COUNT - 1;

		if (isHalf || isLast)
		{
			x *= -1;
			z = 8.0f;
		}
	}
}

void Terrain::render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	TerrainShader* terrainShader)
{
	XMMATRIX scaling = XMMatrixScaling(scale.x, scale.y, scale.z);
	XMMATRIX translation = XMMatrixTranslation(position.x, position.y, position.z);
	XMMATRIX worldMatrix = scaling * translation;

	sendData(deviceContext);
	terrainShader->setShaderParameters(deviceContext, worldMatrix, viewMatrix, projectionMatrix,
		texture, streetLampLightDiffuseColours, streetLampLightPositions);
	terrainShader->render(deviceContext, getIndexCount());
}

void Terrain::addImGui()
{
	ImGui::SliderFloat("Ground X Scale", &scale.x, 0, 2);
	ImGui::SliderFloat("Ground Y Scale", &scale.y, -1000, 1000);
	ImGui::SliderFloat("Ground Z Scale", &scale.z, 0, 1);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Ground X Pos", &position.x, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Ground Y Pos", &position.y, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Ground Z Pos", &position.z, -100, 100, "%.3f", 5.f);
}