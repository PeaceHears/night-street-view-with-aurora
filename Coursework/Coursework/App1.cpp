// Lab1.cpp
// Lab 1 example, simple coloured triangle mesh
#include "App1.h"
#include "Wave.h"
#include "Land.h"
#include "Sky.h"
#include "TextureShader.h"
#include "ShadowShader.h"
#include "DepthShader.h"
#include "LightShader.h"
#include "AuroraShader.h"
#include "TerrainShader.h"
#include "ManipulationShader.h"
#include "TwinkleShader.h"
#include "ShineShader.h"
#include "SpotlightShader.h"
#include "CarShader.h"
#include "MoonShader.h"
#include "BridgeShader.h"
#include "MultipleShadowShader.h"
#include "TessellationShader.h"

App1::App1()
{

}

App1::~App1()
{
	// Run base application deconstructor
	BaseApplication::~BaseApplication();

	// Release the Direct3D object.
	if (land)
	{
		delete land;
		land = 0;
	}

	if (sky)
	{
		delete sky;
		sky = 0;
	}
}

void App1::init(HINSTANCE hinstance, HWND hwnd, int _screenWidth, int _screenHeight, Input *in, bool VSYNC, bool FULL_SCREEN)
{
	BaseApplication::init(hinstance, hwnd, _screenWidth, _screenHeight, in, VSYNC, FULL_SCREEN);

	camera->setPosition(0.0f, 0.0f, -12.0f);

	screenSizeWidth = (float) _screenWidth;
	screenSizeHeight = (float) _screenHeight;

	textureMgr->loadTexture(L"moon", L"res/textures/moon.jpg");
	textureMgr->loadTexture(L"terrain", L"res/textures/terrain.jpg");
	textureMgr->loadTexture(L"road", L"res/textures/road.jpg");
	textureMgr->loadTexture(L"bridge", L"res/models/bridge/bridge.png");
	textureMgr->loadTexture(L"house", L"res/models/house/house.png");
	textureMgr->loadTexture(L"brick", L"res/textures/brick.dds");
	textureMgr->loadTexture(L"street_lamp", L"res/models/street_lamp/street_lamp.png");
	textureMgr->loadTexture(L"aurora", L"res/textures/aurora.png");
	textureMgr->loadTexture(L"height", L"res/textures/height.png");
	textureMgr->loadTexture(L"crosswalk", L"res/textures/crosswalk.png");
	textureMgr->loadTexture(L"red", L"res/textures/red.png");
	textureMgr->loadTexture(L"yellow", L"res/textures/yellow.png");
	textureMgr->loadTexture(L"green", L"res/textures/green.png");
	textureMgr->loadTexture(L"car", L"res/models/car/car.png");
	textureMgr->loadTexture(L"drone", L"res/models/drone/drone.jpg");
	textureMgr->loadTexture(L"stop_sign", L"res/models/stop_sign/stop_sign.png");

	auto* device = renderer->getDevice();
	auto* deviceContext = renderer->getDeviceContext();

	orthoMesh = new OrthoMesh(device, deviceContext, screenSizeWidth, screenSizeHeight);
	renderTexture = new RenderTexture(device, screenSizeWidth, screenSizeHeight, SCREEN_NEAR, SCREEN_DEPTH);

	textureShader = new TextureShader(device, hwnd);
	depthShader = new DepthShader(device, hwnd);
	shadowShader = new ShadowShader(device, hwnd);
	lightShader = new LightShader(device, hwnd);
	auroraShader = new AuroraShader(device, hwnd);
	terrainShader = new TerrainShader(device, hwnd);
	manipulationShader = new ManipulationShader(device, hwnd);
	twinkleShader = new TwinkleShader(device, hwnd);
	shineShader = new ShineShader(device, hwnd);
	carSpotlightShader = new SpotlightShader(device, hwnd);
	carShader = new CarShader(device, hwnd);
	moonShader = new MoonShader(device, hwnd);
	bridgeShader = new BridgeShader(device, hwnd);
	multipleShadowShader = new MultipleShadowShader(device, hwnd);
	tessellationShader = new TessellationShader(device, hwnd);

	int shadowMapWidth = 1024;
	int shadowMapHeight = 1024;
	int sceneWidth = 100;
	int sceneHeight = 100;

	shadowMap = new ShadowMap(device, shadowMapWidth, shadowMapHeight);

	light = new Light();
	light->setAmbientColour(0.3f, 0.3f, 0.3f, 1.0f);
	light->setDiffuseColour(1.0f, 1.0f, 1.0f, 1.0f);
	light->setDirection(0.0f, -0.7f, 0.7f);
	light->setPosition(0.f, 0.f, -10.f);
	light->generateOrthoMatrix((float)sceneWidth, (float)sceneHeight, 0.1f, 100.f);

	auto* terrainTexture = textureMgr->getTexture(L"terrain");
	auto* roadTexture = textureMgr->getTexture(L"road");
	auto* carTexture = textureMgr->getTexture(L"car");
	auto* crosswalkTexture = textureMgr->getTexture(L"crosswalk");
	auto* bridgeTexture = textureMgr->getTexture(L"bridge");
	auto* houseTexture = textureMgr->getTexture(L"house");
	auto* streetLampTexture = textureMgr->getTexture(L"street_lamp");
	auto* trafficLightSignPoleTexture = textureMgr->getTexture(L"brick");
	auto* redTexture = textureMgr->getTexture(L"red");
	auto* yellowTexture = textureMgr->getTexture(L"yellow");
	auto* greenTexture = textureMgr->getTexture(L"green");
	auto* mountainTexture = textureMgr->getTexture(L"height");
	auto* droneTexture = textureMgr->getTexture(L"drone");
	auto* stopSignTexture = textureMgr->getTexture(L"stop_sign");

	auto* moonTexture = textureMgr->getTexture(L"moon");
	auto* auroraTexture = textureMgr->getTexture(L"aurora");

	const auto& bridgeModelFilePath = "res/models/bridge/bridge.obj";
	const auto& houseModelFilePath = "res/models/house/house.fbx";
	const auto& streetLampFilePath = "res/models/street_lamp/street_lamp.fbx";
	const auto& stopSignFilePath = "res/models/stop_sign/stop_sign.obj";
	const auto& carModelFilePath = "res/models/car/car.obj";
	
	land = new Land(terrainShader, shadowShader, shineShader, lightShader, carSpotlightShader, 
		manipulationShader, carShader, bridgeShader, textureShader, multipleShadowShader, tessellationShader,
		terrainTexture, roadTexture, carTexture, crosswalkTexture, 
		bridgeTexture, houseTexture, streetLampTexture, 
		trafficLightSignPoleTexture, redTexture, yellowTexture, greenTexture,
		mountainTexture, droneTexture, stopSignTexture,
		screenSizeWidth, screenSizeHeight, SCREEN_NEAR, SCREEN_DEPTH);
	land->init(device, deviceContext, 
		carModelFilePath, bridgeModelFilePath, houseModelFilePath, streetLampFilePath, stopSignFilePath);

	sky = new Sky(moonShader, twinkleShader, auroraShader, 
		yellowTexture, moonTexture, auroraTexture,
		screenSizeWidth, screenSizeHeight);
	sky->init(device, deviceContext);
}

bool App1::frame()
{
	bool result;

	result = BaseApplication::frame();
	if (!result)
	{
		return false;
	}
	
	time += timer->getTime();
	sky->getAuroraWave()->setTime(time);

	// Render the graphics.
	result = render();
	if (!result)
	{
		return false;
	}

	return true;
}

bool App1::render()
{
	firstPass();
	depthPass();
	finalPass();

	return true;
}

void App1::firstPass()
{
	auto* deviceContext = renderer->getDeviceContext();

	// Set the render target to be the render to texture and clear it
	renderTexture->setRenderTarget(deviceContext);
	renderTexture->clearRenderTarget(deviceContext, 0.0f, 0.0f, 0.0f, 1.0f);

	// Generate the view matrix based on the camera's position.
	camera->update();

	XMFLOAT3 cameraPosition = camera->getPosition();
	XMMATRIX viewMatrix = camera->getViewMatrix();
	XMMATRIX projectionMatrix = renderer->getProjectionMatrix();

	land->render(cameraPosition, viewMatrix, projectionMatrix, shadowMap->getDepthMapSRV(), light, renderer, isShadowsOff);
	sky->render(cameraPosition, viewMatrix, projectionMatrix, time, isStarEffectsOff, isAuroraEffectsOff);

	// Reset the render target back to the original back buffer and not the render to texture anymore.
	renderer->setBackBufferRenderTarget();
}

void App1::depthPass()
{
	land->depthPass(shadowMap, depthShader, renderer);
}

void App1::finalPass()
{
	// Clear the scene. (default blue colour)
	renderer->beginScene(0.0f, 0.0f, 0.0f, 1.0f);

	// Get the world, view, projection, and ortho matrices from the camera and Direct3D objects.
	renderer->setZBuffer(false);
	XMMATRIX worldMatrix = renderer->getWorldMatrix();
	XMMATRIX orthoMatrix = renderer->getOrthoMatrix();  // ortho matrix for 2D rendering
	XMMATRIX orthoViewMatrix = camera->getOrthoViewMatrix();

	auto* deviceContext = renderer->getDeviceContext();

	orthoMesh->sendData(deviceContext);
	textureShader->setShaderParameters(deviceContext, worldMatrix, orthoViewMatrix, orthoMatrix, renderTexture->getShaderResourceView());
	textureShader->render(deviceContext, orthoMesh->getIndexCount());
	renderer->setZBuffer(true);

	// Render GUI
	gui();

	// Present the rendered scene to the screen.
	renderer->endScene();
}

void App1::gui()
{
	// Force turn off unnecessary shader stages.
	renderer->getDeviceContext()->GSSetShader(NULL, NULL, 0);
	renderer->getDeviceContext()->HSSetShader(NULL, NULL, 0);
	renderer->getDeviceContext()->DSSetShader(NULL, NULL, 0);

	// Build UI
	ImGui::Text("FPS: %.2f", timer->getFPS());
	ImGui::Checkbox("Wireframe mode", &wireframeToggle);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	const auto cameraPosition = camera->getPosition();
	const auto cameraRotation = camera->getRotation();

	ImGui::Text("Camera X Position: %.2f", cameraPosition.x);
	ImGui::Text("Camera Y Position: %.2f", cameraPosition.y);
	ImGui::Text("Camera Z Position: %.2f", cameraPosition.z);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::Text("Camera X Rotation: %.2f", cameraRotation.x);
	ImGui::Text("Camera Y Rotation: %.2f", cameraRotation.y);
	ImGui::Text("Camera Z Rotation: %.2f", cameraRotation.z);

	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	ImGui::Checkbox("Turn off star effects", &isStarEffectsOff);
	ImGui::Checkbox("Turn off aurora effects", &isAuroraEffectsOff);
	ImGui::Checkbox("Turn off shadow effects", &isShadowsOff);

	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	land->addImGui();

	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	sky->addImGui();

	// Render UI
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}