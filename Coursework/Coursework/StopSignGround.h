#pragma once

#include "DXF.h"

class DepthShader;
class MultipleShadowShader;
class StopSign;

class StopSignGround : public PlaneMesh
{
public:
	StopSignGround(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext,
		ID3D11ShaderResourceView* _texture, ID3D11ShaderResourceView* _stopSignTexture, const std::string& _stopSignModelFilePath,
		const float _screenWidth, const float _screenHeight, const float _screenNear, const float _screenDepth);
	~StopSignGround();

	void render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		MultipleShadowShader* multipleShadowShader, const bool isShadowsOff);
	void depthPass(DepthShader* depthShader, D3D* renderer);
	void depthPass2(DepthShader* depthShader, D3D* renderer);
	void addImGui();

private:
	XMFLOAT3 scale;
	XMFLOAT3 position;

	XMFLOAT3 trafficLightFirstPosition;
	XMFLOAT3 trafficLightSecondPosition;

	XMFLOAT3 shadowFirstRotation;
	XMFLOAT3 shadowFirstScale;
	XMFLOAT3 shadowFirstPosition;

	XMFLOAT3 shadowSecondRotation;
	XMFLOAT3 shadowSecondScale;
	XMFLOAT3 shadowSecondPosition;

	float shadowMapBias = 0.0f;

	ID3D11DeviceContext* deviceContext = nullptr;
	ID3D11ShaderResourceView* texture = nullptr;

	StopSign* stopSign = nullptr;

	Light* trafficLightFirst = nullptr;
	Light* trafficLightSecond = nullptr;

	RenderTexture* renderTexture = nullptr;
	RenderTexture* renderTexture2 = nullptr;

	void createTrafficLights(const float screenNear, const float screenDepth);
};

