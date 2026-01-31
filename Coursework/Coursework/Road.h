#pragma once

#include "DXF.h"

class ShadowShader;
class SpotlightShader;
class DepthShader;
class ShadowMap;

class Crosswalk;

class Road : public PlaneMesh
{
public:
	Road(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext,
		ID3D11ShaderResourceView* _texture, ID3D11ShaderResourceView* _crosswalkTexture, 
		ID3D11ShaderResourceView* _droneTexture);
	~Road();

	void render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ShadowShader* shadowShader, SpotlightShader* spotlightShader,
		ID3D11ShaderResourceView* depthMapSRV, const bool isShadowsOff);
	void depthPass(ShadowMap* shadowMap, DepthShader* depthShader, D3D* renderer);

	void addImGui();

private:
	XMFLOAT3 scale;
	XMFLOAT3 position;

	XMFLOAT3 droneScale;
	XMFLOAT3 dronePosition;

	float roadLightOrthoMatrixScreenWidth = 0.0f;
	float roadLightOrthoMatrixScreenHeight = 0.0f;
	float roadLightOrthoMatrixNear = 0.0f;
	float roadLightOrthoMatrixFar = 0.0f;

	ID3D11DeviceContext* deviceContext = nullptr;
	ID3D11ShaderResourceView* texture = nullptr;
	ID3D11ShaderResourceView* droneTexture = nullptr;

	Crosswalk* crosswalk;

	Light* light = nullptr;
	AModel* drone = nullptr;

	void renderDrone(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ShadowShader* shadowShader, ID3D11ShaderResourceView* depthMapSRV);
};

