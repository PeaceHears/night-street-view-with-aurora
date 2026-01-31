#pragma once

#include "DXF.h"

class ShadowShader;
class ShineShader;
class LightShader;

class TrafficLightSign
{
public:
	TrafficLightSign(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext,
		ID3D11ShaderResourceView* _poleTexture, ID3D11ShaderResourceView* _redTexture,
		ID3D11ShaderResourceView* _yellowTexture, ID3D11ShaderResourceView* _greenTexture);
	~TrafficLightSign();

	void render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ShadowShader* shadowShader, ShineShader* shineShader, LightShader* lightShader, 
		ID3D11ShaderResourceView* depthMapSRV, Light* light, const XMFLOAT3& cameraPosition);
	void addImGui();

private:
	XMFLOAT3 poleScale;
	XMFLOAT3 polePosition;
	XMFLOAT3 colourfulAreaScale;
	XMFLOAT3 colourfulAreaPosition;

	ID3D11DeviceContext* deviceContext = nullptr;

	ID3D11ShaderResourceView* poleTexture = nullptr;
	ID3D11ShaderResourceView* redTexture = nullptr;
	ID3D11ShaderResourceView* yellowTexture = nullptr;
	ID3D11ShaderResourceView* greenTexture = nullptr;

	CubeMesh* pole = nullptr;
	QuadMesh* redArea = nullptr;
	QuadMesh* yellowArea = nullptr;
	QuadMesh* greenArea = nullptr;

	Light* trafficLight = nullptr;

	void create(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext);
	void createLight();

	void renderPole(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ShadowShader* shadowShader, ID3D11ShaderResourceView* depthMapSRV, Light* light);
	void renderColourfulAreas(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ShineShader* shineShader, LightShader* lightShader, ID3D11ShaderResourceView* depthMapSRV, const XMFLOAT3& cameraPosition);
};

