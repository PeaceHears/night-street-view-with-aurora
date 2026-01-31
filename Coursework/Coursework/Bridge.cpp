#include "Bridge.h"
#include "d3d11.h"
#include "TessellationShader.h"

Bridge::Bridge(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, 
	ID3D11ShaderResourceView* _texture, const std::string& _file) :
	AModel(_device, _file)
{
	rotation = XMFLOAT3(0.0f, 0.0f, 0.0f);
	scale = XMFLOAT3(1.0f, 1.0f, 1.0f);
	position = XMFLOAT3(0.0f, -4.5f, 33.0f);

	deviceContext = _deviceContext;
	texture = _texture;
}

Bridge::~Bridge()
{

}

void Bridge::render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	TessellationShader* tessellationShader)
{
	const float rotationRadianX = XMConvertToRadians(rotation.x);
	const float rotationRadianY = XMConvertToRadians(rotation.y);
	const float rotationRadianZ = XMConvertToRadians(rotation.z);

	XMMATRIX rotationRPY = XMMatrixRotationRollPitchYaw(rotationRadianY, rotationRadianX, rotationRadianZ);
	XMMATRIX scaling = XMMatrixScaling(scale.x, scale.y, scale.z);
	XMMATRIX translation = XMMatrixTranslation(position.x, position.y, position.z);
	XMMATRIX worldMatrix = rotationRPY * scaling * translation;

	const float tessellationAmount = 3.0f;

	sendData(deviceContext, D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST);
	tessellationShader->setShaderParameters(deviceContext,
		worldMatrix, viewMatrix, projectionMatrix, texture, tessellationAmount);
	tessellationShader->render(deviceContext, getIndexCount());
}

void Bridge::addImGui()
{
	ImGui::SliderFloat("Bridge X Rot", &rotation.x, 0, 360);
	ImGui::SliderFloat("Bridge Y Rot", &rotation.y, 0, 360);
	ImGui::SliderFloat("Bridge Z Rot", &rotation.z, 0, 360);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Bridge X Scale", &scale.x, 0, 1);
	ImGui::SliderFloat("Bridge Y Scale", &scale.y, 0, 1);
	ImGui::SliderFloat("Bridge Z Scale", &scale.z, 0, 1);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Bridge X Pos", &position.x, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Bridge Y Pos", &position.y, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Bridge Z Pos", &position.z, -100, 100, "%.3f", 5.f);
}