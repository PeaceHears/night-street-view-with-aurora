#pragma once

#include "DXF.h"

using namespace std;
using namespace DirectX;

class BridgeShader : public BaseShader
{
private:
	struct LightBufferType
	{
		XMFLOAT4 ambient;
		XMFLOAT4 diffuse;
		XMFLOAT3 direction;
		XMFLOAT3 position;
		XMFLOAT2 padding;
	};

public:
	BridgeShader(ID3D11Device* device, HWND hwnd);
	~BridgeShader();

	void setShaderParameters(ID3D11DeviceContext* deviceContext,
		const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ID3D11ShaderResourceView* texture, Light* light);

private:
	void initShader(const wchar_t* cs, const wchar_t* ps);

private:
	ID3D11Buffer* matrixBuffer;
	ID3D11SamplerState* sampleState;
	ID3D11Buffer* lightBuffer;
};

