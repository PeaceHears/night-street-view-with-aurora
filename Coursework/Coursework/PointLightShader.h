#pragma once

#include "DXF.h"

using namespace std;
using namespace DirectX;

class PointLight;

class PointLightShader : public BaseShader
{
private:
	struct PointLightBufferType
	{
		XMFLOAT4 colour;
		XMFLOAT3 position;
		float intensity;
		float range;
		XMFLOAT3 padding;
	};

public:
	PointLightShader(ID3D11Device* device, HWND hwnd);
	~PointLightShader();

	void setShaderParameters(ID3D11DeviceContext* deviceContext,
		const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ID3D11ShaderResourceView* texture, PointLight& pointLight);

private:
	void initShader(const wchar_t* cs, const wchar_t* ps);

private:
	ID3D11Buffer* matrixBuffer;
	ID3D11Buffer* pointLightBuffer;
	ID3D11SamplerState* sampleState;
};

