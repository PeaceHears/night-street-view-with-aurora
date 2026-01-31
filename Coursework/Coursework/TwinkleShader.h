#pragma once

#include "DXF.h"

using namespace std;
using namespace DirectX;

class TwinkleShader : public BaseShader
{
private:
	struct ScreenSizeBufferType
	{
		float screenSizeWidth;
		float screenSizeHeight;
		int isStarEffectsOff;
		float padding;
	};

	struct TimeBufferType
	{
		float time;
		XMFLOAT3 padding;
	};

public:
	TwinkleShader(ID3D11Device* device, HWND hwnd);
	~TwinkleShader();

	void setShaderParameters(ID3D11DeviceContext* deviceContext,
		const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ID3D11ShaderResourceView* texture, const float time,
		const float screenSizeWidth, const float screenSizeHeight, const bool isStarEffectsOff);

private:
	void initShader(const wchar_t* cs, const wchar_t* ps);

private:
	ID3D11Buffer* matrixBuffer;
	ID3D11SamplerState* sampleState;
	ID3D11Buffer* screenSizeBuffer;
	ID3D11Buffer* timeBuffer;
};

