#pragma once

#include <directxmath.h>
#include <d3d11.h>
#include "Constants.h"
#include "Aurora.h"

using namespace DirectX;

class MoonShader;
class TwinkleShader;
class AuroraShader;

class Star;
class Moon;

class Sky
{
public:
	Sky(MoonShader* _moonShader, TwinkleShader* _twinkleShader, AuroraShader* _auroraShader,
		ID3D11ShaderResourceView* _starTexture, ID3D11ShaderResourceView* _moonTexture, ID3D11ShaderResourceView* _auroraTexture,
		const float _screenSizeWidth, const float _screenSizeHeight);
	~Sky();

	void init(ID3D11Device* device, ID3D11DeviceContext* deviceContext);
	void render(const XMFLOAT3& cameraPosition, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix, 
		const float time, const bool isStarEffectsOff, const bool isAuroraEffectsOff);
	void addImGui();

	Wave* getAuroraWave() { return aurora->getWave(); }

private:
	float screenSizeWidth;
	float screenSizeHeight;

	bool isStarEffectsOff = false;

	MoonShader* moonShader = nullptr;
	TwinkleShader* twinkleShader = nullptr;
	AuroraShader* auroraShader = nullptr;

	ID3D11ShaderResourceView* starTexture = nullptr;
	ID3D11ShaderResourceView* moonTexture = nullptr;
	ID3D11ShaderResourceView* auroraTexture = nullptr;

	Star* stars[Coursework::Constants::STAR_COUNT];
	Moon* moon = nullptr;
	Aurora* aurora = nullptr;

	void renderStars(const XMFLOAT3& cameraPosition, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		const float time, const bool isStarEffectsOff);
	void renderMoon(const XMFLOAT3& cameraPosition, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix);
	void renderAurora(const XMFLOAT3& cameraPosition, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		const bool isAuroraEffectsOff);
};

