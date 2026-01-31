#pragma once

#include "DXF.h"

class TessellationShader;

class Bridge : public AModel
{
public:
	Bridge(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, 
		ID3D11ShaderResourceView* _texture, const std::string& _file);
	~Bridge();

	void render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		TessellationShader* tessellationShader);
	void addImGui();

private:
	XMFLOAT3 rotation;
	XMFLOAT3 scale;
	XMFLOAT3 position;

	ID3D11DeviceContext* deviceContext = nullptr;
	ID3D11ShaderResourceView* texture = nullptr;
};

