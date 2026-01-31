#include "Car.h"
#include "d3d11.h"
#include "CarShader.h"
#include "Light.h"
#include "Spotlight.h"

Car::Car(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext,
	ID3D11ShaderResourceView* _texture, const std::string& _file) :
	AModel(_device, _file)
{
	rotation = XMFLOAT3(90.0f, 0.0f, 0.0f);
	scale = XMFLOAT3(0.025f, 0.025f, 0.025f);
	//position = XMFLOAT3(0.0f, -2.0f, -2.0f);
	position = XMFLOAT3(1.5f, -5.0f, 20.0f);

	deviceContext = _deviceContext;
	texture = _texture;

	createHeadlights();
}

Car::~Car()
{

}

void Car::createHeadlights()
{
	auto* firstHeadLight = new Light();
	firstHeadLight->setDiffuseColour(1.0f, 1.0f, 1.0f, 1.0f);
	firstHeadLight->setDirection(1.0f, 1.0f, 1.0f);
	firstHeadLight->setPosition(-1.0f, 1.0f, 1.0f);
	firstHeadLight->setSpecularPower(10.0f);

	headLights[0] = new Spotlight();
	headLights[0]->setLight(*firstHeadLight);
	headLights[0]->setRange(1000.0f);
	headLights[0]->setCone(20.0f);
	headLights[0]->setAmbientIntensity(10.0f);

	auto* secondHeadLight = new Light();
	secondHeadLight->setDiffuseColour(0.0f, 1.0f, 0.0f, 1.0f);
	secondHeadLight->setDirection(1.0f, 1.0f, 1.0f);
	secondHeadLight->setPosition(1.0f, 1.0f, 1.0f);
	secondHeadLight->setSpecularPower(10.0f);

	headLights[1] = new Spotlight();
	headLights[1]->setLight(*secondHeadLight);
	headLights[1]->setRange(1000.0f);
	headLights[1]->setCone(20.0f);
	headLights[1]->setAmbientIntensity(10.0f);
}

void Car::render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	CarShader* carShader, const XMFLOAT3& cameraPosition)
{
	const float rotationRadianX = XMConvertToRadians(rotation.x);
	const float rotationRadianY = XMConvertToRadians(rotation.y);
	const float rotationRadianZ = XMConvertToRadians(rotation.z);

	XMMATRIX modelRotation = XMMatrixRotationRollPitchYaw(rotationRadianY, rotationRadianX, rotationRadianZ);
	XMMATRIX scaling = XMMatrixScaling(scale.x, scale.y, scale.z);
	XMMATRIX translation = XMMatrixTranslation(position.x, position.y, position.z);
	XMMATRIX worldMatrix = modelRotation * scaling * translation;

	sendData(deviceContext);
	carShader->setShaderParameters(deviceContext,
		worldMatrix, viewMatrix, projectionMatrix,
		texture, headLights, cameraPosition);
	carShader->render(deviceContext, getIndexCount());
}

void Car::addImGui()
{
	ImGui::SliderFloat("Car X Scale", &scale.x, 0, 1);
	ImGui::SliderFloat("Car Y Scale", &scale.y, 0, 1);
	ImGui::SliderFloat("Car Z Scale", &scale.z, 0, 1);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Car X Pos", &position.x, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Car Y Pos", &position.y, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Car Z Pos", &position.z, -100, 100, "%.3f", 5.f);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	auto* leftHeadLightSpotlight = headLights[0];
	auto& leftHeadLight = leftHeadLightSpotlight->getLight();
	
	auto& leftHeadLightPosition = leftHeadLight.getPosition();

	if (ImGui::SliderFloat("Car Left HeadLight X Pos", &leftHeadLightPosition.x, -100, 100) ||
		ImGui::SliderFloat("Car Left HeadLight Y Pos", &leftHeadLightPosition.y, -100, 100) ||
		ImGui::SliderFloat("Car Left HeadLight Z Pos", &leftHeadLightPosition.z, -100, 100))
	{
		leftHeadLight.setPosition(leftHeadLightPosition.x, leftHeadLightPosition.y, leftHeadLightPosition.z);
		headLights[0]->setLight(leftHeadLight);
	}

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	auto& leftHeadLightDirection = leftHeadLight.getDirection();

	if (ImGui::SliderFloat("Car Left HeadLight X Dir", &leftHeadLightDirection.x, -10, 10) ||
		ImGui::SliderFloat("Car Left HeadLight Y Dir", &leftHeadLightDirection.y, -10, 10) ||
		ImGui::SliderFloat("Car Left HeadLight Z Dir", &leftHeadLightDirection.z, -10, 10))
	{
		leftHeadLight.setDirection(leftHeadLightDirection.x, leftHeadLightDirection.y, leftHeadLightDirection.z);
		headLights[0]->setLight(leftHeadLight);
	}

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	float leftHeadLightRange = leftHeadLightSpotlight->getRange();

	if (ImGui::SliderFloat("Car Left HeadLight X Range", &leftHeadLightRange, 0, 2000))
	{
		headLights[0]->setRange(leftHeadLightRange);
	}

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	float leftHeadLightAngle = leftHeadLightSpotlight->getCone();

	if (ImGui::SliderFloat("Car Left HeadLight X Angle", &leftHeadLightAngle, 0, 2000))
	{
		headLights[0]->setCone(leftHeadLightAngle);
	}

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	float leftHeadLightAmbientIntensity = leftHeadLightSpotlight->getAmbientIntensity();

	if (ImGui::SliderFloat("Car Left HeadLight X Ambient Intensity", &leftHeadLightAmbientIntensity, 0, 2000))
	{
		headLights[0]->setAmbientIntensity(leftHeadLightAmbientIntensity);
	}

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	float leftHeadLightSpec = leftHeadLight.getSpecularPower();

	if (ImGui::SliderFloat("Car Left HeadLight X Spec", &leftHeadLightSpec, 0, 2000))
	{
		leftHeadLight.setSpecularPower(leftHeadLightSpec);
		headLights[0]->setLight(leftHeadLight);
	}

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	//auto* rightHeadLightSpotlight = headLights[1];
	//auto& rightHeadLight = rightHeadLightSpotlight->getLight();

	//auto& rightHeadLightPosition = rightHeadLight.getPosition();

	//if (ImGui::SliderFloat("Car Right HeadLight X Pos", &rightHeadLightPosition.x, -100, 100) ||
	//	ImGui::SliderFloat("Car Right HeadLight Y Pos", &rightHeadLightPosition.y, -100, 100) ||
	//	ImGui::SliderFloat("Car Right HeadLight Z Pos", &rightHeadLightPosition.z, -100, 100))
	//{
	//	rightHeadLight.setPosition(rightHeadLightPosition.x, rightHeadLightPosition.y, rightHeadLightPosition.z);
	//	headLights[1]->setLight(rightHeadLight);
	//}

	//ImGui::Dummy(ImVec2(5.0f, 5.0f));

	//auto& rightHeadLightDirection = rightHeadLight.getDirection();

	//if (ImGui::SliderFloat("Car Right HeadLight X Dir", &rightHeadLightDirection.x, -10, 10) ||
	//	ImGui::SliderFloat("Car Right HeadLight Y Dir", &rightHeadLightDirection.y, -10, 10) ||
	//	ImGui::SliderFloat("Car Right HeadLight Z Dir", &rightHeadLightDirection.z, -10, 10))
	//{
	//	rightHeadLight.setDirection(rightHeadLightDirection.x, rightHeadLightDirection.y, rightHeadLightDirection.z);
	//	headLights[1]->setLight(rightHeadLight);
	//}
}