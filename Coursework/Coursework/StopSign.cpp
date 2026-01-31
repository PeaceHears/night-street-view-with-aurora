#include "StopSign.h"
#include "d3d11.h"
#include "DepthShader.h"
#include "MultipleShadowShader.h"

StopSign::StopSign(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext,
	ID3D11ShaderResourceView* _texture,
	const std::string& _file) : AModel(_device, _file)
{
	rotation = XMFLOAT3(130.0f, 0.0f, 0.0f);
	scale = XMFLOAT3(0.045f, 0.03f, 0.03f);
	position = XMFLOAT3(-6.0f, -5.1f, 6.0f);

	deviceContext = _deviceContext;
	texture = _texture;
}

StopSign::~StopSign()
{

}

void StopSign::depthPass(const XMMATRIX& translationMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	DepthShader* depthShader)
{
	const float rotationRadianX = XMConvertToRadians(rotation.x);
	const float rotationRadianY = XMConvertToRadians(rotation.y);
	const float rotationRadianZ = XMConvertToRadians(rotation.z);

	XMMATRIX modelRotation = XMMatrixRotationRollPitchYaw(rotationRadianY, rotationRadianX, rotationRadianZ);
	XMMATRIX scaling = XMMatrixScaling(scale.x, scale.y, scale.z);
	XMMATRIX worldMatrix = modelRotation * scaling * translationMatrix;

	sendData(deviceContext);
	depthShader->setShaderParameters(deviceContext,
		worldMatrix, viewMatrix, projectionMatrix);
	depthShader->render(deviceContext, getIndexCount());
}

void StopSign::render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	MultipleShadowShader* multipleShadowShader, ID3D11ShaderResourceView* depthMap, 
	ID3D11ShaderResourceView* depthMap2, Light* light, Light* light2, const float shadowMapBias)
{
	const float rotationRadianX = XMConvertToRadians(rotation.x);
	const float rotationRadianY = XMConvertToRadians(rotation.y);
	const float rotationRadianZ = XMConvertToRadians(rotation.z);

	XMMATRIX modelRotation = XMMatrixRotationRollPitchYaw(rotationRadianY, rotationRadianX, rotationRadianZ);
	XMMATRIX scaling = XMMatrixScaling(scale.x, scale.y, scale.z);
	XMMATRIX translation = XMMatrixTranslation(position.x, position.y, position.z);
	XMMATRIX worldMatrix = modelRotation * scaling * translation;

	sendData(deviceContext);
	multipleShadowShader->setShaderParameters(deviceContext,
		worldMatrix, viewMatrix, projectionMatrix, texture, depthMap, depthMap2, light, light2, shadowMapBias);
	multipleShadowShader->render(deviceContext, getIndexCount());
}

void StopSign::addImGui()
{
	ImGui::SliderFloat("Stop Sign X Rot", &rotation.x, 0, 360);
	ImGui::SliderFloat("Stop Sign Y Rot", &rotation.y, 0, 360);
	ImGui::SliderFloat("Stop Sign Z Rot", &rotation.z, 0, 360);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Stop Sign X Scale", &scale.x, 0, 1);
	ImGui::SliderFloat("Stop Sign Y Scale", &scale.y, 0, 2);
	ImGui::SliderFloat("Stop Sign Z Scale", &scale.z, 0, 1);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Stop Sign X Pos", &position.x, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Stop Sign Y Pos", &position.y, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Stop Sign Z Pos", &position.z, -100, 100, "%.3f", 5.f);
}