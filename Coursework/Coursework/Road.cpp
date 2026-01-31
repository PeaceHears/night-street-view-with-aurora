#include "Road.h"
#include "d3d11.h"
#include "ShadowShader.h"
#include "SpotlightShader.h"
#include "Crosswalk.h"
#include "ShadowMap.h"
#include "DepthShader.h"

Road::Road(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext,
	ID3D11ShaderResourceView* _texture, ID3D11ShaderResourceView* _crosswalkTexture, ID3D11ShaderResourceView* _droneTexture) :
	PlaneMesh(_device, _deviceContext)
{
	scale = XMFLOAT3(0.075f, 500.0f, 1.0f);
	position = XMFLOAT3(-3.75f, -5.0f, 0.0f);

	droneScale = XMFLOAT3(0.5f, 0.5f, 0.5f);
	dronePosition = XMFLOAT3(1.5f, -4.9f, 13.0f);

	roadLightOrthoMatrixScreenWidth = 3.75f;
	roadLightOrthoMatrixScreenHeight = 17.0f;
	roadLightOrthoMatrixNear = 0.1f;
	roadLightOrthoMatrixFar = 100.0f;

	deviceContext = _deviceContext;
	texture = _texture;
	droneTexture = _droneTexture;

	crosswalk = new Crosswalk(_device, _deviceContext, _crosswalkTexture);

	drone = new AModel(_device, "res/models/drone/drone.obj");

	light = new Light();
	light->setAmbientColour(0.3f, 0.3f, 0.3f, 1.0f);
	light->setDiffuseColour(1.0f, 1.0f, 1.0f, 1.0f);
	light->setDirection(0.0f, -0.7f, 0.7f);
	light->setPosition(1.8f, 10.f, -10.f);
	light->generateOrthoMatrix(roadLightOrthoMatrixScreenWidth, roadLightOrthoMatrixScreenHeight, 
		roadLightOrthoMatrixNear, roadLightOrthoMatrixFar);
}

Road::~Road()
{

}

void Road::depthPass(ShadowMap* shadowMap, DepthShader* depthShader, D3D* renderer)
{
	// Set the render target to be the render to texture.
	shadowMap->BindDsvAndSetNullRenderTarget(deviceContext);

	// get the world, view, and projection matrices from the camera and d3d objects.
	light->generateViewMatrix();
	XMMATRIX lightViewMatrix = light->getViewMatrix();
	XMMATRIX lightProjectionMatrix = light->getOrthoMatrix();

	XMMATRIX roadScaling = XMMatrixScaling(scale.x, scale.y, scale.z);
	XMMATRIX roadTranslation = XMMatrixTranslation(position.x, position.y, position.z);
	XMMATRIX roadWorldMatrix = roadScaling * roadTranslation;

	sendData(deviceContext);
	depthShader->setShaderParameters(deviceContext, roadWorldMatrix, lightViewMatrix, lightProjectionMatrix);
	depthShader->render(deviceContext, getIndexCount());
	 
	XMMATRIX droneScaling = XMMatrixScaling(1.0f, 1.0f, 1.0f);
	XMMATRIX droneTranslation = XMMatrixTranslation(dronePosition.x, 1.0f, 1.0f);
	XMMATRIX droneWorldMatrix = droneScaling * droneTranslation;

	drone->sendData(deviceContext);
	depthShader->setShaderParameters(deviceContext, droneWorldMatrix, lightViewMatrix, lightProjectionMatrix);
	depthShader->render(renderer->getDeviceContext(), drone->getIndexCount());

	// Set back buffer as render target and reset view port.
	renderer->setBackBufferRenderTarget();
	renderer->resetViewport();
}

void Road::render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	ShadowShader* shadowShader, SpotlightShader* spotlightShader,
	ID3D11ShaderResourceView* depthMapSRV, const bool isShadowsOff)
{
	XMMATRIX roadScaling = XMMatrixScaling(scale.x, scale.y, scale.z);
	XMMATRIX roadTranslation = XMMatrixTranslation(position.x, position.y, position.z);
	XMMATRIX roadWorldMatrix = roadScaling * roadTranslation;

	sendData(deviceContext);
	shadowShader->setShaderParameters(deviceContext,
		roadWorldMatrix, viewMatrix, projectionMatrix,
		texture, depthMapSRV, light, isShadowsOff);
	shadowShader->render(deviceContext, getIndexCount());

	crosswalk->render(viewMatrix, projectionMatrix, spotlightShader);
	renderDrone(viewMatrix, projectionMatrix, shadowShader, depthMapSRV);
}

void Road::renderDrone(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix, 
	ShadowShader* shadowShader, ID3D11ShaderResourceView* depthMapSRV)
{
	XMMATRIX droneScaling = XMMatrixScaling(droneScale.x, droneScale.y, droneScale.z);
	XMMATRIX droneTranslation = XMMatrixTranslation(dronePosition.x, dronePosition.y, dronePosition.z);
	XMMATRIX droneWorldMatrix = droneScaling * droneTranslation;

	drone->sendData(deviceContext);
	shadowShader->setShaderParameters(deviceContext,
		droneWorldMatrix, viewMatrix, projectionMatrix,
		droneTexture, depthMapSRV, light);
	shadowShader->render(deviceContext, drone->getIndexCount());
}

void Road::addImGui()
{
	ImGui::SliderFloat("Road X Scale", &scale.x, 0, 1);
	ImGui::SliderFloat("Road Y Scale", &scale.y, -1000, 1000);
	ImGui::SliderFloat("Road Z Scale", &scale.z, -1000, 1000);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Road X Pos", &position.x, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Road Y Pos", &position.y, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Road Z Pos", &position.z, -100, 100, "%.3f", 5.f);

	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	crosswalk->addImGui();

	const auto& lightDirection = light->getDirection();

	float xDirection = lightDirection.x;
	float yDirection = lightDirection.y;
	float zDirection = lightDirection.z;

	if (ImGui::SliderFloat("Road Light X Dir", &xDirection, -1, 1) ||
		ImGui::SliderFloat("Road Light Y Dir", &yDirection, -1, 1) ||
		ImGui::SliderFloat("Road Light Z Dir", &zDirection, -1, 1))
	{
		light->setDirection(xDirection, yDirection, zDirection);
	}

	const auto& lightPosition = light->getPosition();

	float xPosition = lightPosition.x;
	float yPosition = lightPosition.y;
	float zPosition = lightPosition.z;

	if (ImGui::SliderFloat("Road Light X Pos", &xPosition, -10, 10) ||
		ImGui::SliderFloat("Road Light Y Pos", &yPosition, -10, 10) ||
		ImGui::SliderFloat("Road Light Z Pos", &zPosition, -10, 10))
	{
		light->setPosition(xPosition, yPosition, zPosition);
	}

	if (ImGui::SliderFloat("Road Light Ortho Matrix Screen Width", &roadLightOrthoMatrixScreenWidth, 0, 100) ||
		ImGui::SliderFloat("Road Light Ortho Matrix Screen Height", &roadLightOrthoMatrixScreenHeight, 0, 100) ||
		ImGui::SliderFloat("Road Light Ortho Matrix Near", &roadLightOrthoMatrixNear, 0, 100) ||
		ImGui::SliderFloat("Road Light Ortho Matrix Far", &roadLightOrthoMatrixFar, 0, 100))
	{
		light->generateOrthoMatrix(roadLightOrthoMatrixScreenWidth, roadLightOrthoMatrixScreenHeight, 
			roadLightOrthoMatrixNear, roadLightOrthoMatrixFar);
	}
}