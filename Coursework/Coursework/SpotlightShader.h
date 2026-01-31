#pragma once

#include "DXF.h"

using namespace std;
using namespace DirectX;

class Spotlight;

class SpotlightShader : public BaseShader
{
private:
	struct SpotlightBufferType
	{
		XMFLOAT3 position;
		float range;
		XMFLOAT3 direction;
		float cone;
		XMFLOAT3 attenuation;
		XMFLOAT4 ambient;
		XMFLOAT4 diffuse;
		float padding;
	};

public:
	SpotlightShader(ID3D11Device* device, HWND hwnd);
	~SpotlightShader();

	void setShaderParameters(ID3D11DeviceContext* deviceContext,
		const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ID3D11ShaderResourceView* texture, Spotlight* spotlight);

private:
	void initShader(const wchar_t* cs, const wchar_t* ps);

private:
	ID3D11Buffer* matrixBuffer;
	ID3D11SamplerState* sampleState;
	ID3D11Buffer* spotlightBuffer;
};

