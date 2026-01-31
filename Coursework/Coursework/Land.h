#pragma once

#include "DXF.h"
#include "Constants.h"

class TerrainShader;
class ShadowShader;
class ShineShader;
class LightShader;
class SpotlightShader;
class ManipulationShader;
class CarShader;
class DepthShader;
class BridgeShader;
class TextureShader;
class MultipleShadowShader;
class TessellationShader;

class ShadowMap;

class Terrain;
class Road;
class Car;
class Bridge;
class House;
class StreetLamp;
class TrafficLightSign;
class StopSignGround;
class Mountain;

class Land
{
public:
	Land(TerrainShader* _terrainShader, ShadowShader* _shadowShader, ShineShader* _shineShader, 
		LightShader* _lightShader, SpotlightShader* _spotlightShader, ManipulationShader* _manipulationShader,
		CarShader* _carShader, BridgeShader* _bridgeShader, TextureShader* _textureShader, MultipleShadowShader* multipleShadowShader,
		TessellationShader* _tessellationShader,
		ID3D11ShaderResourceView* _terrainTexture, ID3D11ShaderResourceView* _roadTexture,
		ID3D11ShaderResourceView* _carTexture, ID3D11ShaderResourceView* _crosswalkTexture,
		ID3D11ShaderResourceView* _bridgeTexture, ID3D11ShaderResourceView* _houseTexture,
		ID3D11ShaderResourceView* _streetLampTexture, ID3D11ShaderResourceView* _trafficLightSignPoleTexture,
		ID3D11ShaderResourceView* _trafficLightRedTexture, ID3D11ShaderResourceView* _trafficLightYellowTexture,
		ID3D11ShaderResourceView* _trafficLightGreenTexture, ID3D11ShaderResourceView* _mountainTexture,
		ID3D11ShaderResourceView* _droneTexture, ID3D11ShaderResourceView* _stopSignTexture,
		const float _screenSizeWidth, const float _screenSizeHeight, const float _screenNear, const float _screenDepth);
	~Land();
	
	void init(ID3D11Device* device, ID3D11DeviceContext* deviceContext,
		const std::string& carModelFilePath, const std::string& bridgeModelFilePath, 
		const std::string& houseModelFilePath, const std::string& streetLampModelFilePath,
		const std::string& stopSignModelFilePath);

	void depthPass(ShadowMap* shadowMap, DepthShader* depthShader, D3D* renderer);

	void render(const XMFLOAT3& cameraPosition, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ID3D11ShaderResourceView* depthMapSRV, Light* light, D3D* renderer, const bool isShadowsOff);

	void addImGui();

private:
	float screenSizeWidth = 0.0f;
	float screenSizeHeight = 0.0f;
	float screenNear = 0.0f;
	float screenDepth = 0.0f;

	TerrainShader* terrainShader = nullptr;
	ShadowShader* shadowShader = nullptr;
	ShineShader* shineShader = nullptr;
	LightShader* lightShader = nullptr;
	SpotlightShader* spotlightShader = nullptr;
	ManipulationShader* manipulationShader = nullptr;
	CarShader* carShader = nullptr;
	BridgeShader* bridgeShader = nullptr;
	TextureShader* textureShader = nullptr;
	MultipleShadowShader* multipleShadowShader = nullptr;
	TessellationShader* tessellationShader = nullptr;

	ID3D11ShaderResourceView* terrainTexture = nullptr;
	ID3D11ShaderResourceView* roadTexture = nullptr;
	ID3D11ShaderResourceView* carTexture = nullptr;
	ID3D11ShaderResourceView* crosswalkTexture = nullptr;
	ID3D11ShaderResourceView* bridgeTexture = nullptr;
	ID3D11ShaderResourceView* houseTexture = nullptr;
	ID3D11ShaderResourceView* streetLampTexture = nullptr;
	ID3D11ShaderResourceView* trafficLightSignPoleTexture = nullptr;
	ID3D11ShaderResourceView* trafficLightRedTexture = nullptr;
	ID3D11ShaderResourceView* trafficLightYellowTexture = nullptr;
	ID3D11ShaderResourceView* trafficLightGreenTexture = nullptr;
	ID3D11ShaderResourceView* mountainTexture = nullptr;
	ID3D11ShaderResourceView* droneTexture = nullptr;
	ID3D11ShaderResourceView* stopSignTexture = nullptr;

	Terrain* terrain = nullptr;
	Road* road = nullptr;
	Car* car = nullptr;
	Bridge* bridge = nullptr;
	House* houses[Coursework::Constants::HOUSE_COUNT];
	StreetLamp* streetLamps[Coursework::Constants::STREET_LAMP_COUNT];
	TrafficLightSign* trafficLightSign = nullptr;
	StopSignGround* stopSignGround = nullptr;
	Mountain* mountain = nullptr;


	void renderHouses(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ID3D11ShaderResourceView* depthMapSRV, Light* light);

	void renderStreetLamps(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ID3D11ShaderResourceView* depthMapSRV, Light* light);
};
