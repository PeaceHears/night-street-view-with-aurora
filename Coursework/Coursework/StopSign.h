#pragma once

#include "DXF.h"

class DepthShader;
class MultipleShadowShader;

class StopSign : public AModel
{
public:
	StopSign(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext,
		ID3D11ShaderResourceView* _texture,
		const std::string& _file);
	~StopSign();

	void render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		MultipleShadowShader* multipleShadowShader, ID3D11ShaderResourceView* depthMap,
		ID3D11ShaderResourceView* depthMap2, Light* light, Light* light2, const float shadowMapBias);
	void depthPass(const XMMATRIX& translationMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		DepthShader* depthShader);
	void addImGui();

private:
	XMFLOAT3 rotation;
	XMFLOAT3 scale;
	XMFLOAT3 position;

	XMFLOAT3 groundScale;
	XMFLOAT3 groundPosition;

	ID3D11DeviceContext* deviceContext = nullptr;

	ID3D11ShaderResourceView* texture = nullptr;
};

