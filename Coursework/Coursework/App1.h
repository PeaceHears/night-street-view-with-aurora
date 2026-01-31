// Application.h
#ifndef _APP1_H
#define _APP1_H

// Includes
#include "DXF.h"
#include "Constants.h"

class OrthoMesh;
class RenderTexture;

class TextureShader;
class ShadowShader;
class DepthShader;
class LightShader;
class AuroraShader;
class TerrainShader;
class ManipulationShader;
class TwinkleShader;
class ShineShader;
class SpotlightShader;
class CarShader;
class MoonShader;
class BridgeShader;
class MultipleShadowShader;
class TessellationShader;

class Land;
class Sky;

class App1 : public BaseApplication
{
public:

	App1();
	~App1();
	void init(HINSTANCE hinstance, HWND hwnd, int screenWidth, int screenHeight, Input* in, bool VSYNC, bool FULL_SCREEN);

	bool frame();

protected:
	bool render();
	void gui();

private:
	float time = 0.0f;
	float screenSizeWidth;
	float screenSizeHeight;

	bool isStarEffectsOff = false;
	bool isAuroraEffectsOff = false;
	bool isShadowsOff = false;

	ID3D11Device* device = nullptr;
	ID3D11DeviceContext* deviceContext = nullptr;

	OrthoMesh* orthoMesh = nullptr;
	RenderTexture* renderTexture = nullptr;

	Land* land = nullptr;
	Sky* sky = nullptr;

	ShadowShader* shadowShader = nullptr;
	TextureShader* textureShader = nullptr;
	DepthShader* depthShader = nullptr;
	LightShader* lightShader = nullptr;
	AuroraShader* auroraShader = nullptr;
	TerrainShader* terrainShader = nullptr;
	ManipulationShader* manipulationShader = nullptr;
	TwinkleShader* twinkleShader = nullptr;
	ShineShader* shineShader = nullptr;
	SpotlightShader* carSpotlightShader = nullptr;
	CarShader* carShader = nullptr;
	MoonShader* moonShader = nullptr;
	BridgeShader* bridgeShader = nullptr;
	MultipleShadowShader* multipleShadowShader = nullptr;
	TessellationShader* tessellationShader = nullptr;

	ShadowMap* shadowMap = nullptr;

	Light* light = nullptr;

	void firstPass();
	void depthPass();
	void finalPass();
};

#endif