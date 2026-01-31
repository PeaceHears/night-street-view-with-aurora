#pragma once

#include "DXF.h"

class ShadowShader;

class StreetLamp : public AModel
{
public:
	StreetLamp(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, 
		ID3D11ShaderResourceView* _texture, const std::string& _file);
	~StreetLamp();

	void render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ShadowShader* shadowShader, ID3D11ShaderResourceView* depthMapSRV, Light* light,
		const float rotationX, const float positionX, const float positionZ);

	const float getRotationX() const { return rotation.x; }
	const float getPositionX() const { return position.x; }
	const float getPositionZ() const { return position.z; }

private:
	XMFLOAT3 rotation;
	XMFLOAT3 scale;
	XMFLOAT3 position;

	ID3D11DeviceContext* deviceContext = nullptr;

	ID3D11ShaderResourceView* texture = nullptr;
};

