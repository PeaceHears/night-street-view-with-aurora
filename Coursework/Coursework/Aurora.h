#pragma once

#include "DXF.h"

class AuroraShader;
class Wave;

class Aurora : public PlaneMesh
{
public:
	Aurora(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, ID3D11ShaderResourceView* _texture);
	~Aurora();

	void render(const XMFLOAT3& cameraPosition, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		AuroraShader* auroraShader, const float screenSizeWidth, const float screenSizeHeight,
		const bool isAuroraEffectsOff);
	void addImGui();

	Wave* getWave() { return wave; }

private:
	XMFLOAT3 rotation;
	XMFLOAT3 scale;
	XMFLOAT3 position;

	ID3D11DeviceContext* deviceContext = nullptr;
	ID3D11ShaderResourceView* texture = nullptr;

	Wave* wave;

	void createWave();
};

