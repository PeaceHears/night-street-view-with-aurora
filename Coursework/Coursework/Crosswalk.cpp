#include "Crosswalk.h"
#include "d3d11.h"
#include "SpotlightShader.h"
#include "Spotlight.h"

Crosswalk::Crosswalk(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, ID3D11ShaderResourceView* _texture) :
	PlaneMesh(_device, _deviceContext)
{
	scale = XMFLOAT3(0.075f, 1.0f, 0.07f);
	position = XMFLOAT3(-3.75f, -4.9f, 10.0f);

	carSpotlightAttenuation = XMFLOAT3(0.03f, 0.03f, 0.0f);
	carSpotlightRange = 1000.0f;
	carSpotlightCone = 20.0f;

	deviceContext = _deviceContext;
	texture = _texture;

	createCarSpotlight();
}

Crosswalk::~Crosswalk()
{

}

void Crosswalk::createCarSpotlight()
{
	auto* carHeadlightForSpotlight = new Light();
	carHeadlightForSpotlight->setDiffuseColour(1.0f, 1.0f, 1.0f, 1.0f);
	carHeadlightForSpotlight->setAmbientColour(0.25f, 0.27f, 0.27f, 1.0f);
	carHeadlightForSpotlight->setDirection(0.1f, 0.0f, 1.0f);
	carHeadlightForSpotlight->setPosition(0.1f, 0.0f, 0.0f);

	carSpotlight = new Spotlight();
	carSpotlight->setLight(*carHeadlightForSpotlight);
	carSpotlight->setAttenuation(carSpotlightAttenuation);
	carSpotlight->setRange(carSpotlightRange);
	carSpotlight->setCone(carSpotlightCone);
}

void Crosswalk::render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	SpotlightShader* spotlightShader)
{
	XMMATRIX scaling = XMMatrixScaling(scale.x, scale.y, scale.z);
	XMMATRIX translation = XMMatrixTranslation(position.x, position.y, position.z);
	XMMATRIX worldMatrix = scaling * translation;

	sendData(deviceContext);
	spotlightShader->setShaderParameters(deviceContext,
		worldMatrix, viewMatrix, projectionMatrix,
		texture, carSpotlight);
	spotlightShader->render(deviceContext, getIndexCount());
}

void Crosswalk::addImGui()
{
	ImGui::SliderFloat("Crosswalk X Scale", &scale.x, 0, 1);
	ImGui::SliderFloat("Crosswalk Y Scale", &scale.y, 0, 1);
	ImGui::SliderFloat("Crosswalk Z Scale", &scale.z, 0, 1);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Crosswalk X Pos", &position.x, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Crosswalk Y Pos", &position.y, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Crosswalk Z Pos", &position.z, -100, 100, "%.3f", 5.f);

	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	auto& carHeadlight = carSpotlight->getLight();
	auto carHeadlightDirection = carHeadlight.getDirection();

	if (ImGui::SliderFloat("Car Spotlight X Dir", &carHeadlightDirection.x, 0, 1) ||
		ImGui::SliderFloat("Car Spotlight Y Dir", &carHeadlightDirection.y, 0, 1) ||
		ImGui::SliderFloat("Car Spotlight Z Dir", &carHeadlightDirection.z, 0, 1))
	{
		carHeadlight.setDirection(carHeadlightDirection.x, carHeadlightDirection.y, carHeadlightDirection.z);
	}

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	auto carHeadlightPosition = carHeadlight.getPosition();

	if (ImGui::SliderFloat("Car Spotlight X Pos", &carHeadlightPosition.x, -100, 100) ||
		ImGui::SliderFloat("Car Spotlight Y Pos", &carHeadlightPosition.y, -100, 100) ||
		ImGui::SliderFloat("Car Spotlight Z Pos", &carHeadlightPosition.z, -100, 100))
	{
		carHeadlight.setPosition(carHeadlightPosition.x, carHeadlightPosition.y, carHeadlightPosition.z);
	}

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	if (ImGui::SliderFloat("Car Spotlight Attenuation X", &carSpotlightAttenuation.x, 0, 1) ||
		ImGui::SliderFloat("Car Spotlight Attenuation Y", &carSpotlightAttenuation.y, 0, 1) ||
		ImGui::SliderFloat("Car Spotlight Attenuation Z", &carSpotlightAttenuation.z, 0, 1))
	{
		carSpotlight->setAttenuation(carSpotlightAttenuation);
	}

	if (ImGui::SliderFloat("Car Spotlight Range", &carSpotlightRange, 0, 10000))
	{
		carSpotlight->setRange(carSpotlightRange);
	}

	if (ImGui::SliderFloat("Car Spotlight Cone", &carSpotlightCone, 0, 100))
	{
		carSpotlight->setCone(carSpotlightCone);
	}
}