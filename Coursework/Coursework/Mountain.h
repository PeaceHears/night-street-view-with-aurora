#pragma once

#include "DXF.h"

class ManipulationShader;

class Mountain : public PlaneMesh
{
public:
	Mountain(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, ID3D11ShaderResourceView* _texture);
	~Mountain();

	void render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ManipulationShader* manipulationShader);
	void addImGui();

private:
	XMFLOAT3 scale;
	XMFLOAT3 position;

	ID3D11DeviceContext* deviceContext = nullptr;
	ID3D11ShaderResourceView* texture = nullptr;

	ManipulationShader* manipulationShader;

	Light* light;

	void createLight();
};

