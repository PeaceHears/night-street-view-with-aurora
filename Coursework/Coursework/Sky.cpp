#include "Sky.h"
#include "d3d11.h"
#include "MoonShader.h"
#include "TwinkleShader.h"
#include "AuroraShader.h"
#include "Star.h"
#include "Moon.h"

Sky::Sky(MoonShader* _moonShader, TwinkleShader* _twinkleShader, AuroraShader* _auroraShader,
	ID3D11ShaderResourceView* _starTexture, ID3D11ShaderResourceView* _moonTexture, ID3D11ShaderResourceView* _auroraTexture,
	const float _screenSizeWidth, const float _screenSizeHeight)
{
	screenSizeWidth = _screenSizeWidth;
	screenSizeHeight = _screenSizeHeight;

	moonShader = _moonShader;
	twinkleShader = _twinkleShader;
	auroraShader = _auroraShader;

	starTexture = _starTexture;
	moonTexture = _moonTexture;
	auroraTexture = _auroraTexture;
}

Sky::~Sky()
{
	for (int i = 0; i < Coursework::Constants::STAR_COUNT; i++)
	{
		delete stars[i];
		stars[i] = nullptr;
	}

	if (moon)
	{
		delete moon;
		moon = nullptr;
	}

	if (aurora)
	{
		delete aurora;
		aurora = nullptr;
	}
}

void Sky::init(ID3D11Device* device, ID3D11DeviceContext* deviceContext)
{
	for (int i = 0; i < Coursework::Constants::STAR_COUNT; i++)
	{
		stars[i] = new Star(device, deviceContext, starTexture);
	}

	moon = new Moon(device, deviceContext, moonTexture);
	aurora = new Aurora(device, deviceContext, auroraTexture);
}

void Sky::render(const XMFLOAT3& cameraPosition, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	const float time, const bool isStarEffectsOff, const bool isAuroraEffectsOff)
{
	renderStars(cameraPosition, viewMatrix, projectionMatrix, time, isStarEffectsOff);
	renderMoon(cameraPosition, viewMatrix, projectionMatrix);
	renderAurora(cameraPosition, viewMatrix, projectionMatrix, isAuroraEffectsOff);
}

void Sky::renderStars(const XMFLOAT3& cameraPosition, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	const float time, const bool isStarEffectsOff)
{
	for (int i = 0; i < Coursework::Constants::STAR_COUNT; i++)
	{
		stars[i]->render(cameraPosition, viewMatrix, projectionMatrix, twinkleShader, time, screenSizeWidth, screenSizeHeight, isStarEffectsOff);
	}
}

void Sky::renderMoon(const XMFLOAT3& cameraPosition, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix)
{
	moon->render(cameraPosition, viewMatrix, projectionMatrix, moonShader);
}

void Sky::renderAurora(const XMFLOAT3& cameraPosition, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	const bool isAuroraEffectsOff)
{
	aurora->render(cameraPosition, viewMatrix, projectionMatrix, auroraShader, screenSizeWidth, screenSizeHeight, isAuroraEffectsOff);
}

void Sky::addImGui()
{
	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	moon->addImGui();

	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	aurora->addImGui();

	ImGui::Dummy(ImVec2(5.0f, 10.0f));
}