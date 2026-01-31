#pragma once

#include "DXF.h"

class TwinkleShader;

class Star : public TriangleMesh
{
public:
	Star(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, ID3D11ShaderResourceView* _texture);
	~Star();

	void render(const XMFLOAT3& cameraPosition, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		TwinkleShader* twinkleShader, const float time, const float screenSizeWidth, const float screenSizeHeight,
		const bool isStarEffectsOff);

private:
	XMFLOAT3 position;

	ID3D11DeviceContext* deviceContext = nullptr;
	ID3D11ShaderResourceView* texture = nullptr;

	void calculateRandomPosition();
};

