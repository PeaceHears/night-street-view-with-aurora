#include "Mountain.h"
#include "d3d11.h"
#include "ManipulationShader.h"

Mountain::Mountain(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, ID3D11ShaderResourceView* _texture) :
	PlaneMesh(_device, _deviceContext)
{
	scale = XMFLOAT3(0.3f, 0.3f, 0.3f);
	position = XMFLOAT3(25.0f, -5.2f, 70.0f);

	deviceContext = _deviceContext;
	texture = _texture;

	createLight();
}

Mountain::~Mountain()
{

}

void Mountain::createLight()
{
	light = new Light();
	light->setDiffuseColour(1.0f, 1.0f, 1.0f, 1.0f);
	light->setDirection(-1.0f, -1.0f, 1.0f);
}

void Mountain::render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	ManipulationShader* manipulationShader)
{
	XMMATRIX scaling = XMMatrixScaling(scale.x, scale.y, scale.z);
	XMMATRIX translation = XMMatrixTranslation(position.x, position.y, position.z);
	XMMATRIX worldMatrix = scaling * translation;

	sendData(deviceContext);
	manipulationShader->setShaderParameters(deviceContext,
		worldMatrix, viewMatrix, projectionMatrix,
		texture, light);
	manipulationShader->render(deviceContext, getIndexCount());
}

void Mountain::addImGui()
{
	ImGui::SliderFloat("Mountain X Scale", &scale.x, 0, 1);
	ImGui::SliderFloat("Mountain Y Scale", &scale.y, 0, 1);
	ImGui::SliderFloat("Mountain Z Scale", &scale.z, 0, 1);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Mountain X Pos", &position.x, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Mountain Y Pos", &position.y, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Mountain Z Pos", &position.z, -100, 100, "%.3f", 5.f);
}