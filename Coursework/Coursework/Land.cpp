#include "Land.h"
#include "Terrain.h"
#include "Road.h"
#include "Car.h"
#include "Bridge.h"
#include "House.h"
#include "StreetLamp.h"
#include "TrafficLightSign.h"
#include "StopSignGround.h"
#include "Mountain.h"
#include "ShadowMap.h"
#include "DepthShader.h"

Land::Land(TerrainShader* _terrainShader, ShadowShader* _shadowShader, ShineShader* _shineShader,
	LightShader* _lightShader, SpotlightShader* _spotlightShader, ManipulationShader* _manipulationShader,
	CarShader* _carShader, BridgeShader* _bridgeShader, TextureShader* _textureShader, MultipleShadowShader* _multipleShadowShader,
	TessellationShader* _tessellationShader,
	ID3D11ShaderResourceView* _terrainTexture, ID3D11ShaderResourceView* _roadTexture,
	ID3D11ShaderResourceView* _carTexture, ID3D11ShaderResourceView* _crosswalkTexture,
	ID3D11ShaderResourceView* _bridgeTexture, ID3D11ShaderResourceView* _houseTexture,
	ID3D11ShaderResourceView* _streetLampTexture, ID3D11ShaderResourceView* _trafficLightSignPoleTexture,
	ID3D11ShaderResourceView* _trafficLightRedTexture, ID3D11ShaderResourceView* _trafficLightYellowTexture,
	ID3D11ShaderResourceView* _trafficLightGreenTexture, ID3D11ShaderResourceView* _mountainTexture,
	ID3D11ShaderResourceView* _droneTexture, ID3D11ShaderResourceView* _stopSignTexture,
	const float _screenSizeWidth, const float _screenSizeHeight, const float _screenNear, const float _screenDepth)
{
	screenSizeWidth = _screenSizeWidth;
	screenSizeHeight = _screenSizeHeight;
	screenNear = _screenNear;
	screenDepth = _screenDepth;

	terrainShader = _terrainShader;
	shadowShader = _shadowShader;
	shineShader = _shineShader;
	lightShader = _lightShader;
	spotlightShader = _spotlightShader;
	manipulationShader = _manipulationShader;
	carShader = _carShader;
	bridgeShader = _bridgeShader;
	textureShader = _textureShader;
	multipleShadowShader = _multipleShadowShader;
	tessellationShader = _tessellationShader;

	terrainTexture = _terrainTexture;
	roadTexture = _roadTexture;
	carTexture = _carTexture;
	crosswalkTexture = _crosswalkTexture;
	bridgeTexture = _bridgeTexture;
	houseTexture = _houseTexture;
	streetLampTexture = _streetLampTexture;
	trafficLightSignPoleTexture = _trafficLightSignPoleTexture;
	trafficLightRedTexture = _trafficLightRedTexture;
	trafficLightYellowTexture = _trafficLightYellowTexture;
	trafficLightGreenTexture = _trafficLightGreenTexture;
	mountainTexture = _mountainTexture;
	droneTexture = _droneTexture;
	stopSignTexture = _stopSignTexture;
}

Land::~Land()
{
	if (terrain)
	{
		delete terrain;
		terrain = nullptr;
	}

	if (road)
	{
		delete road;
		road = nullptr;
	}

	if (car)
	{
		delete car;
		car = nullptr;
	}

	if (bridge)
	{
		delete bridge;
		bridge = nullptr;
	}

	for (int i = 0; i < Coursework::Constants::HOUSE_COUNT; i++)
	{
		delete houses[i];
		houses[i] = nullptr;
	}

	for (int i = 0; i < Coursework::Constants::STREET_LAMP_COUNT; i++)
	{
		delete streetLamps[i];
		streetLamps[i] = nullptr;
	}

	if (trafficLightSign)
	{
		delete trafficLightSign;
		trafficLightSign = nullptr;
	}

	if (mountain)
	{
		delete mountain;
		mountain = nullptr;
	}
}

void Land::init(ID3D11Device* device, ID3D11DeviceContext* deviceContext,
	const std::string& carModelFilePath, const std::string& bridgeModelFilePath,
	const std::string& houseModelFilePath, const std::string& streetLampModelFilePath,
	const std::string& stopSignModelFilePath)
{
	terrain = new Terrain(device, deviceContext, terrainTexture);
	road = new Road(device, deviceContext, roadTexture, crosswalkTexture, droneTexture);
	car = new Car(device, deviceContext, carTexture, carModelFilePath);
	bridge = new Bridge(device, deviceContext, bridgeTexture, bridgeModelFilePath);

	for (int i = 0; i < Coursework::Constants::HOUSE_COUNT; i++)
	{
		houses[i] = new House(device, deviceContext, houseTexture, houseModelFilePath);
	}

	for (int i = 0; i < Coursework::Constants::STREET_LAMP_COUNT; i++)
	{
		streetLamps[i] = new StreetLamp(device, deviceContext, streetLampTexture, streetLampModelFilePath);
	}

	trafficLightSign = new TrafficLightSign(device, deviceContext, 
		trafficLightSignPoleTexture, trafficLightRedTexture, trafficLightYellowTexture, trafficLightGreenTexture);

	stopSignGround = new StopSignGround(device, deviceContext, terrainTexture, stopSignTexture, stopSignModelFilePath, 
		screenSizeWidth, screenSizeHeight, screenNear, screenDepth);

	mountain = new Mountain(device, deviceContext, mountainTexture);
}

void Land::depthPass(ShadowMap* shadowMap, DepthShader* depthShader, D3D* renderer)
{
	stopSignGround->depthPass(depthShader, renderer);
	road->depthPass(shadowMap, depthShader, renderer);

	stopSignGround->depthPass2(depthShader, renderer);
}

void Land::render(const XMFLOAT3& cameraPosition, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	ID3D11ShaderResourceView* depthMapSRV, Light* light, D3D* renderer, const bool isShadowsOff)
{
	terrain->render(viewMatrix, projectionMatrix, terrainShader);
	road->render(viewMatrix, projectionMatrix,
		shadowShader, spotlightShader, depthMapSRV, isShadowsOff);
	car->render(viewMatrix, projectionMatrix, carShader, cameraPosition);
	bridge->render(viewMatrix, projectionMatrix, tessellationShader);
	renderHouses(viewMatrix, projectionMatrix, depthMapSRV, light);
	renderStreetLamps(viewMatrix, projectionMatrix, depthMapSRV, light);
	trafficLightSign->render(viewMatrix, projectionMatrix, 
		shadowShader, shineShader, lightShader, 
		depthMapSRV, light, cameraPosition);
	stopSignGround->render(viewMatrix, projectionMatrix, multipleShadowShader, isShadowsOff);
	mountain->render(viewMatrix, projectionMatrix, manipulationShader);
}

void Land::renderHouses(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	ID3D11ShaderResourceView* depthMapSRV, Light* light)
{
	auto* firstHouse = houses[0];

	float rotationX = firstHouse->getRotationX();
	float positionX = firstHouse->getPositionX();
	float positionZ = firstHouse->getPositionZ();

	const float initialRotationX = rotationX;
	const float initialPositionZ = positionZ;

	for (int i = 0; i < Coursework::Constants::HOUSE_COUNT; i++)
	{
		houses[i]->render(viewMatrix, projectionMatrix, shadowShader, depthMapSRV, light, rotationX, positionX, positionZ);

		positionZ += 10.0f;

		const bool isHalf = i == Coursework::Constants::HOUSE_COUNT / 2 - 1;

		if (isHalf)
		{
			rotationX = 180.0f;
			positionX *= -1;
			positionZ = initialPositionZ;
		}

		const bool isLast = i == Coursework::Constants::HOUSE_COUNT - 1;

		if (isLast)
		{
			rotationX = initialRotationX;
			positionX *= -1;
			positionZ = initialPositionZ;
		}
	}
}

void Land::renderStreetLamps(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	ID3D11ShaderResourceView* depthMapSRV, Light* light)
{
	auto* firstStreetLamp = streetLamps[0];

	float rotationX = firstStreetLamp->getRotationX();
	float positionX = firstStreetLamp->getPositionX();
	float positionZ = firstStreetLamp->getPositionZ();

	const float initialRotationX = rotationX;
	const float initialPositionZ = positionZ;

	for (int i = 0; i < Coursework::Constants::HOUSE_COUNT; i++)
	{
		streetLamps[i]->render(viewMatrix, projectionMatrix, shadowShader, depthMapSRV, light, rotationX, positionX, positionZ);

		positionZ += 10.0f;

		const bool isHalf = i == Coursework::Constants::STREET_LAMP_COUNT / 2 - 1;

		if (isHalf)
		{
			rotationX = 180.0f;
			positionX *= -1;
			positionZ = initialPositionZ;
		}

		const bool isLast = i == Coursework::Constants::STREET_LAMP_COUNT - 1;

		if (isLast)
		{
			rotationX = initialRotationX;
			positionX *= -1;
			positionZ = initialPositionZ;
		}
	}
}

void Land::addImGui()
{
	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	terrain->addImGui();

	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	road->addImGui();

	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	car->addImGui();

	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	bridge->addImGui();

	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	stopSignGround->addImGui();

	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	mountain->addImGui();

	ImGui::Dummy(ImVec2(5.0f, 10.0f));
}