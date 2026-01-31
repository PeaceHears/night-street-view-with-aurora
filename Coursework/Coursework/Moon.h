#pragma once

#include "DXF.h"

class MoonShader;

class Moon : public SphereMesh
{
public:
	Moon(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, ID3D11ShaderResourceView* _texture);
	~Moon();

	void render(const XMFLOAT3& cameraPosition, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		MoonShader* moonShader);
	void addImGui();

private:
	XMFLOAT3 scale;
	XMFLOAT3 position;

	ID3D11DeviceContext* deviceContext = nullptr;
	ID3D11ShaderResourceView* texture = nullptr;

	Light* light;

	void createLight();
};

