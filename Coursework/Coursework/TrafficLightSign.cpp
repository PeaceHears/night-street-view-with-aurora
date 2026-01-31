#include "TrafficLightSign.h"
#include "d3d11.h"
#include "ShadowShader.h"
#include "ShineShader.h"
#include "LightShader.h"

TrafficLightSign::TrafficLightSign(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext,
	ID3D11ShaderResourceView* _poleTexture, ID3D11ShaderResourceView* _redTexture, 
	ID3D11ShaderResourceView* _yellowTexture, ID3D11ShaderResourceView* _greenTexture)
{
	poleScale = XMFLOAT3(0.1f, 1.5f, 0.1f);
	polePosition = XMFLOAT3(-4.0f, -3.5f, 8.0f);

	colourfulAreaScale = XMFLOAT3(0.1f, 0.1f, 0.1f);
	colourfulAreaPosition = XMFLOAT3(-4.0f, -2.2f, 7.89f);

	deviceContext = _deviceContext;
	poleTexture = _poleTexture;
	redTexture = _redTexture;
	yellowTexture = _yellowTexture;
	greenTexture = _greenTexture;

	create(_device, _deviceContext);
}

TrafficLightSign::~TrafficLightSign()
{

}

void TrafficLightSign::create(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext)
{
	pole = new CubeMesh(_device, _deviceContext);
	redArea = new QuadMesh(_device, _deviceContext);
	yellowArea = new QuadMesh(_device, _deviceContext);
	greenArea = new QuadMesh(_device, _deviceContext);

	createLight();
}

void TrafficLightSign::createLight()
{
	trafficLight = new Light();
	trafficLight->setAmbientColour(0.3f, 0.3f, 0.3f, 1.0f);
	trafficLight->setDiffuseColour(1.0f, 1.0f, 1.0f, 1.0f);
	trafficLight->setDirection(1.0f, 1.0f, 1.0f);
}

void TrafficLightSign::render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	ShadowShader* shadowShader, ShineShader* shineShader, LightShader* lightShader,
	ID3D11ShaderResourceView* depthMapSRV, Light* light, const XMFLOAT3& cameraPosition)
{
	renderPole(viewMatrix, projectionMatrix, shadowShader, depthMapSRV, light);
	renderColourfulAreas(viewMatrix, projectionMatrix, shineShader, lightShader, depthMapSRV, cameraPosition);
}

void TrafficLightSign::renderPole(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	ShadowShader* shadowShader, ID3D11ShaderResourceView* depthMapSRV, Light* light)
{
	XMMATRIX poleScaling = XMMatrixScaling(poleScale.x, poleScale.y, poleScale.z);
	XMMATRIX poleTranslation = XMMatrixTranslation(polePosition.x, polePosition.y, polePosition.z);
	XMMATRIX poleWorldMatrix = poleScaling * poleTranslation;

	pole->sendData(deviceContext);
	shadowShader->setShaderParameters(deviceContext,
		poleWorldMatrix, viewMatrix, projectionMatrix,
		poleTexture, depthMapSRV, light);
	shadowShader->render(deviceContext, pole->getIndexCount());
}

void TrafficLightSign::renderColourfulAreas(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	ShineShader* shineShader, LightShader* lightShader, ID3D11ShaderResourceView* depthMapSRV, const XMFLOAT3& cameraPosition)
{
	XMMATRIX trafficLightColourScaling = XMMatrixScaling(colourfulAreaScale.x, colourfulAreaScale.y, colourfulAreaScale.z);
	XMMATRIX trafficLightColourTranslation = XMMatrixTranslation(colourfulAreaPosition.x, colourfulAreaPosition.y, colourfulAreaPosition.z);
	XMMATRIX trafficLightColourWorldMatrix = trafficLightColourScaling * trafficLightColourTranslation;

	const XMFLOAT3 trafficLightPosition = trafficLight->getPosition();
	const float intensity = 3.0f;

	greenArea->sendData(deviceContext);
	lightShader->setShaderParameters(deviceContext,
		trafficLightColourWorldMatrix, viewMatrix, projectionMatrix,
		greenTexture, trafficLight);
	lightShader->render(deviceContext, greenArea->getIndexCount());

	trafficLightColourTranslation = XMMatrixTranslation(colourfulAreaPosition.x - 0.2f, colourfulAreaPosition.y, colourfulAreaPosition.z);
	trafficLightColourWorldMatrix = trafficLightColourScaling * trafficLightColourTranslation;

	yellowArea->sendData(deviceContext);
	lightShader->setShaderParameters(deviceContext,
		trafficLightColourWorldMatrix, viewMatrix, projectionMatrix,
		yellowTexture, trafficLight);
	lightShader->render(deviceContext, yellowArea->getIndexCount());

	trafficLightColourTranslation = XMMatrixTranslation(colourfulAreaPosition.x - 0.4f, colourfulAreaPosition.y, colourfulAreaPosition.z);
	trafficLightColourWorldMatrix = trafficLightColourScaling * trafficLightColourTranslation;

	redArea->sendData(deviceContext);
	shineShader->setShaderParameters(deviceContext,
		trafficLightColourWorldMatrix, viewMatrix, projectionMatrix,
		redTexture, trafficLightPosition, cameraPosition, intensity);
	shineShader->render(deviceContext, redArea->getIndexCount());
}

void TrafficLightSign::addImGui()
{
	ImGui::SliderFloat("Traffic Light Pole X Scale", &poleScale.x, 0, 1);
	ImGui::SliderFloat("Traffic Light Pole Y Scale", &poleScale.y, 0, 2);
	ImGui::SliderFloat("Traffic Light Pole Z Scale", &poleScale.z, 0, 1);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Traffic Light Pole X Pos", &polePosition.x, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Traffic Light Pole Y Pos", &polePosition.y, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Traffic Light Pole Z Pos", &polePosition.z, -100, 100, "%.3f", 5.f);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Traffic Light X Scale", &colourfulAreaScale.x, 0, 1);
	ImGui::SliderFloat("Traffic Light Y Scale", &colourfulAreaScale.y, 0, 1);
	ImGui::SliderFloat("Traffic Light Z Scale", &colourfulAreaScale.z, 0, 1);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Traffic Light X Pos", &colourfulAreaPosition.x, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Traffic Light Y Pos", &colourfulAreaPosition.y, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Traffic Light Z Pos", &colourfulAreaPosition.z, -100, 100, "%.3f", 5.f);
}