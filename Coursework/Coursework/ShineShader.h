#pragma once

#include "DXF.h"

using namespace std;
using namespace DirectX;

class ShineShader : public BaseShader
{
private:
	struct ShineBufferType
	{
		XMFLOAT3 position;
		XMFLOAT3 viewPosition; // Position of the camera/viewer
		float intensity;
		float padding;
	};

public:
	ShineShader(ID3D11Device* device, HWND hwnd);
	~ShineShader();

	void setShaderParameters(ID3D11DeviceContext* deviceContext,
		const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ID3D11ShaderResourceView* texture, const XMFLOAT3 position, const XMFLOAT3 viewPosition, const float intensity);

private:
	void initShader(const wchar_t* cs, const wchar_t* ps);

private:
	ID3D11Buffer* matrixBuffer;
	ID3D11SamplerState* sampleState;
	ID3D11Buffer* shineBuffer;
};

