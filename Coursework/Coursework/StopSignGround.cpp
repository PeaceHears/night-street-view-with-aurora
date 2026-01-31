#include "StopSignGround.h"
#include "d3d11.h"
#include "DepthShader.h"
#include "MultipleShadowShader.h"
#include "StopSign.h"

StopSignGround::StopSignGround(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext,
	ID3D11ShaderResourceView* _texture, ID3D11ShaderResourceView* _stopSignTexture, const std::string& _stopSignModelFilePath,
	const float _screenWidth, const float _screenHeight, const float _screenNear, const float _screenDepth) :
	PlaneMesh(_device, _deviceContext)
{
	scale = XMFLOAT3(0.048f, 0.136f, 0.056f);
	position = XMFLOAT3(-8.55f, -5.0f, 1.612f);

	trafficLightFirstPosition = XMFLOAT3(0.0f, 0.0f, 0.0f);
	trafficLightSecondPosition = XMFLOAT3(0.0f, 0.0f, 0.0f);

	shadowFirstRotation = XMFLOAT3(0.0f, 70.0f, 165.0f);
	shadowFirstScale = XMFLOAT3(0.8f, 0.8f, 0.8f);
	shadowFirstPosition = XMFLOAT3(-3.0f, 0.0f, 0.6f);

	shadowSecondRotation = XMFLOAT3(0.0f, 70.0f, 200.0f);
	shadowSecondScale = XMFLOAT3(0.8f, 0.8f, 0.8f);
	shadowSecondPosition = XMFLOAT3(-1.715f, 0.0f, 0.394f);

	shadowMapBias = 0.0022f;

	deviceContext = _deviceContext;
	texture = _texture;

	renderTexture = new RenderTexture(_device, _screenWidth, _screenHeight, _screenNear, _screenDepth);
	renderTexture2 = new RenderTexture(_device, _screenWidth, _screenHeight, _screenNear, _screenDepth);

	stopSign = new StopSign(_device, _deviceContext, _stopSignTexture, _stopSignModelFilePath);
	createTrafficLights(_screenNear, _screenDepth);
}

StopSignGround::~StopSignGround()
{
	if (stopSign)
	{
		delete stopSign;
		stopSign = nullptr;
	}
}

void StopSignGround::createTrafficLights(const float screenNear, const float screenDepth)
{
	trafficLightFirst = new Light();
	trafficLightFirst->setAmbientColour(0.3f, 0.3f, 0.3f, 1.0f);
	trafficLightFirst->setDiffuseColour(1.0f, 0.0f, 0.0f, 1.0f);
	trafficLightFirst->setDirection(0.174f, -10.0f, 0.739f);
	trafficLightFirst->setPosition(3.409f, 10.0f, -10.f);
	trafficLightFirst->generateProjectionMatrix(screenNear, screenDepth);

	trafficLightSecond = new Light();
	trafficLightSecond->setAmbientColour(0.3f, 0.3f, 0.3f, 1.0f);
	trafficLightSecond->setDiffuseColour(0.0f, 1.0f, 0.0f, 1.0f);
	trafficLightSecond->setDirection(0.109f, -10.0f, 0.601f);
	trafficLightSecond->setPosition(7.043f, 10.0f, -10.0f);
	trafficLightSecond->generateProjectionMatrix(screenNear, screenDepth);
}

void StopSignGround::render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	MultipleShadowShader* multipleShadowShader, const bool isShadowsOff)
{
	XMMATRIX scaling = XMMatrixScaling(scale.x, scale.y, scale.z);
	XMMATRIX translation = XMMatrixTranslation(position.x, position.y, position.z);
	XMMATRIX worldMatrix = scaling * translation;

	sendData(deviceContext);
	multipleShadowShader->setShaderParameters(deviceContext,
		worldMatrix, viewMatrix, projectionMatrix, texture,
		renderTexture->getShaderResourceView(), renderTexture2->getShaderResourceView(),
		trafficLightFirst, trafficLightSecond, shadowMapBias, isShadowsOff);
	multipleShadowShader->render(deviceContext, getIndexCount());

	stopSign->render(viewMatrix, projectionMatrix, multipleShadowShader, 
		renderTexture->getShaderResourceView(), renderTexture2->getShaderResourceView(), 
		trafficLightFirst, trafficLightSecond, shadowMapBias);
}

void StopSignGround::depthPass(DepthShader* depthShader, D3D* renderer)
{
	XMMATRIX translationMatrix, lightViewMatrix, lightProjectionMatrix;

	renderTexture->setRenderTarget(deviceContext);
	renderTexture->clearRenderTarget(deviceContext, 0.0f, 0.0f, 0.0f, 1.0f);

	trafficLightFirst->generateViewMatrix();

	lightViewMatrix = trafficLightFirst->getViewMatrix();
	lightProjectionMatrix = trafficLightFirst->getProjectionMatrix();

	XMMATRIX stopSignGroundScaling = XMMatrixScaling(scale.x, scale.y, scale.z);
	XMMATRIX stopSignGroundTranslation = XMMatrixTranslation(position.x, position.y, position.z);
	XMMATRIX stopSignGroundWorldMatrix = stopSignGroundScaling * stopSignGroundTranslation;

	sendData(deviceContext);
	depthShader->setShaderParameters(deviceContext, stopSignGroundWorldMatrix, lightViewMatrix, lightProjectionMatrix);
	depthShader->render(deviceContext, getIndexCount());

	const float stopSignRotationRadianX = XMConvertToRadians(shadowFirstRotation.x);
	const float stopSignRotationRadianY = XMConvertToRadians(shadowFirstRotation.y);
	const float stopSignRotationRadianZ = XMConvertToRadians(shadowFirstRotation.z);

	XMMATRIX stopSignModelRotation = XMMatrixRotationRollPitchYaw(stopSignRotationRadianY, stopSignRotationRadianX, stopSignRotationRadianZ);
	XMMATRIX stopSignScaling = XMMatrixScaling(shadowFirstScale.x, shadowFirstScale.y, shadowFirstScale.z);
	XMMATRIX stopSignTranslation = XMMatrixTranslation(shadowFirstPosition.x, shadowFirstPosition.y, shadowFirstPosition.z);
	XMMATRIX stopSignWorldMatrix = stopSignModelRotation * stopSignScaling * stopSignTranslation;

	stopSign->depthPass(stopSignWorldMatrix, lightViewMatrix, lightProjectionMatrix, depthShader);

	renderer->setBackBufferRenderTarget();
	renderer->resetViewport();
}

void StopSignGround::depthPass2(DepthShader* depthShader, D3D* renderer)
{
	XMMATRIX translationMatrix, lightViewMatrix, lightProjectionMatrix;

	renderTexture2->setRenderTarget(deviceContext);
	renderTexture2->clearRenderTarget(deviceContext, 0.0f, 0.0f, 0.0f, 1.0f);

	trafficLightSecond->generateViewMatrix();

	// Get the view and orthographic matrices from the light object.
	lightViewMatrix = trafficLightSecond->getViewMatrix();
	lightProjectionMatrix = trafficLightSecond->getProjectionMatrix();

	XMMATRIX stopSignGroundScaling = XMMatrixScaling(scale.x, scale.y, scale.z);
	XMMATRIX stopSignGroundTranslation = XMMatrixTranslation(position.x, position.y, position.z);
	XMMATRIX stopSignGroundWorldMatrix = stopSignGroundScaling * stopSignGroundTranslation;

	sendData(deviceContext);
	depthShader->setShaderParameters(deviceContext, stopSignGroundWorldMatrix, lightViewMatrix, lightProjectionMatrix);
	depthShader->render(deviceContext, getIndexCount());

	const float stopSignRotationRadianX = XMConvertToRadians(shadowSecondRotation.x);
	const float stopSignRotationRadianY = XMConvertToRadians(shadowSecondRotation.y);
	const float stopSignRotationRadianZ = XMConvertToRadians(shadowSecondRotation.z);

	XMMATRIX stopSignModelRotation = XMMatrixRotationRollPitchYaw(stopSignRotationRadianY, stopSignRotationRadianX, stopSignRotationRadianZ);
	XMMATRIX stopSignScaling = XMMatrixScaling(shadowSecondScale.x, shadowSecondScale.y, shadowSecondScale.z);
	XMMATRIX stopSignTranslation = XMMatrixTranslation(shadowSecondPosition.x, shadowSecondPosition.y, shadowSecondPosition.z);
	XMMATRIX stopSignWorldMatrix = stopSignModelRotation * stopSignScaling * stopSignTranslation;

	stopSign->depthPass(stopSignWorldMatrix, lightViewMatrix, lightProjectionMatrix, depthShader);

	renderer->setBackBufferRenderTarget();
	renderer->resetViewport();
}

void StopSignGround::addImGui()
{
	ImGui::SliderFloat("Stop Sign Ground X Scale", &scale.x, 0, 1);
	ImGui::SliderFloat("Stop Sign Ground Y Scale", &scale.y, 0, 2);
	ImGui::SliderFloat("Stop Sign Ground Z Scale", &scale.z, 0, 1);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Stop Sign Ground X Pos", &position.x, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Stop Sign Ground Y Pos", &position.y, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Stop Sign Ground Z Pos", &position.z, -100, 100, "%.3f", 5.f);

	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	const auto& trafficLightFirstDirection = trafficLightFirst->getDirection();

	float trafficLightFirstDirectionX = trafficLightFirstDirection.x;
	float trafficLightFirstDirectionY = trafficLightFirstDirection.y;
	float trafficLightFirstDirectionZ = trafficLightFirstDirection.z;

	if (ImGui::SliderFloat("Traffic Light First X Dir", &trafficLightFirstDirectionX, -10, 10) ||
		ImGui::SliderFloat("Traffic Light First Y Dir", &trafficLightFirstDirectionY, -10, 10) ||
		ImGui::SliderFloat("Traffic Light First Z Dir", &trafficLightFirstDirectionZ, -10, 10))
	{
		trafficLightFirst->setDirection(trafficLightFirstDirectionX, trafficLightFirstDirectionY, trafficLightFirstDirectionZ);
	}

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	const auto& trafficLightFirstPosition = trafficLightFirst->getPosition();

	float trafficLightFirstPositionX = trafficLightFirstPosition.x;
	float trafficLightFirstPositionY = trafficLightFirstPosition.y;
	float trafficLightFirstPositionZ = trafficLightFirstPosition.z;

	if (ImGui::SliderFloat("Traffic Light First X Pos", &trafficLightFirstPositionX, -10, 10) ||
		ImGui::SliderFloat("Traffic Light First Y Pos", &trafficLightFirstPositionY, -10, 10) ||
		ImGui::SliderFloat("Traffic Light First Z Pos", &trafficLightFirstPositionZ, -10, 10))
	{
		trafficLightFirst->setPosition(trafficLightFirstPositionX, trafficLightFirstPositionY, trafficLightFirstPositionZ);
	}

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	const auto& trafficLightSecondDirection = trafficLightSecond->getDirection();

	float trafficLightSecondDirectionX = trafficLightSecondDirection.x;
	float trafficLightSecondDirectionY = trafficLightSecondDirection.y;
	float trafficLightSecondDirectionZ = trafficLightSecondDirection.z;

	if (ImGui::SliderFloat("Traffic Light Second X Dir", &trafficLightSecondDirectionX, -10, 10) ||
		ImGui::SliderFloat("Traffic Light Second Y Dir", &trafficLightSecondDirectionY, -10, 10) ||
		ImGui::SliderFloat("Traffic Light Second Z Dir", &trafficLightSecondDirectionZ, -10, 10))
	{
		trafficLightSecond->setDirection(trafficLightSecondDirectionX, trafficLightSecondDirectionY, trafficLightSecondDirectionZ);
	}

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	const auto& trafficLightSecondPosition = trafficLightSecond->getPosition();

	float trafficLightSecondPositionX = trafficLightSecondPosition.x;
	float trafficLightSecondPositionY = trafficLightSecondPosition.y;
	float trafficLightSecondPositionZ = trafficLightSecondPosition.z;

	if (ImGui::SliderFloat("Traffic Light Second X Pos", &trafficLightSecondPositionX, -10, 10) ||
		ImGui::SliderFloat("Traffic Light Second Y Pos", &trafficLightSecondPositionY, -10, 10) ||
		ImGui::SliderFloat("Traffic Light Second Z Pos", &trafficLightSecondPositionZ, -10, 10))
	{
		trafficLightSecond->setPosition(trafficLightSecondPositionX, trafficLightSecondPositionY, trafficLightSecondPositionZ);
	}

	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	ImGui::SliderFloat("Stop Sign Shadow First X Rot", &shadowFirstRotation.x, 0, 360);
	ImGui::SliderFloat("Stop Sign Shadow First Y Rot", &shadowFirstRotation.y, 0, 360);
	ImGui::SliderFloat("Stop Sign Shadow First Z Rot", &shadowFirstRotation.z, 0, 360);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Stop Sign Shadow First X Scale", &shadowFirstScale.x, 0, 1);
	ImGui::SliderFloat("Stop Sign Shadow First Y Scale", &shadowFirstScale.y, 0, 1);
	ImGui::SliderFloat("Stop Sign Shadow First Z Scale", &shadowFirstScale.z, 0, 1);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Stop Sign Shadow First X Pos", &shadowFirstPosition.x, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Stop Sign Shadow First Y Pos", &shadowFirstPosition.y, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Stop Sign Shadow First Z Pos", &shadowFirstPosition.z, -100, 100, "%.3f", 5.f);

	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	ImGui::SliderFloat("Stop Sign Shadow Second X Rot", &shadowSecondRotation.x, 0, 360);
	ImGui::SliderFloat("Stop Sign Shadow Second Y Rot", &shadowSecondRotation.y, 0, 360);
	ImGui::SliderFloat("Stop Sign Shadow Second Z Rot", &shadowSecondRotation.z, 0, 360);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Stop Sign Shadow Second X Scale", &shadowSecondScale.x, 0, 1);
	ImGui::SliderFloat("Stop Sign Shadow Second Y Scale", &shadowSecondScale.y, 0, 1);
	ImGui::SliderFloat("Stop Sign Shadow Second Z Scale", &shadowSecondScale.z, 0, 1);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Stop Sign Shadow Second X Pos", &shadowSecondPosition.x, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Stop Sign Shadow Second Y Pos", &shadowSecondPosition.y, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Stop Sign Shadow Second Z Pos", &shadowSecondPosition.z, -100, 100, "%.3f", 5.f);

	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	stopSign->addImGui();
}