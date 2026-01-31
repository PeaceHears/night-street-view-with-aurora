// Light shader.h
// Basic single light shader setup
#pragma once

#include "DXF.h"

using namespace std;
using namespace DirectX;


class MultipleShadowShader : public BaseShader
{
private:
	struct MatrixBufferType
	{
		XMMATRIX world;
		XMMATRIX view;
		XMMATRIX projection;
		XMMATRIX lightView;
		XMMATRIX lightProjection;
		XMMATRIX lightView2;
		XMMATRIX lightProjection2;
	};

	struct LightPositionBufferType
	{
		XMFLOAT3 lightPosition;
		float padding;
		XMFLOAT3 lightPosition2;
		float padding2;
	};

	struct LightBufferType
	{
		XMFLOAT4 ambientColour;
		XMFLOAT4 diffuseColour;
		XMFLOAT4 diffuseColour2;
		float bias;
		int isShadowsOff;
		XMFLOAT2 padding;
	};

public:

	MultipleShadowShader(ID3D11Device* device, HWND hwnd);
	~MultipleShadowShader();

	void setShaderParameters(ID3D11DeviceContext* deviceContext,
		XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix,
		ID3D11ShaderResourceView* texture, ID3D11ShaderResourceView* depthMapTexture,
		ID3D11ShaderResourceView* depthMapTexture2, Light* light, Light* light2, 
		const float bias, const bool isShadowsOff = false);

private:
	void initShader(const wchar_t* vs, const wchar_t* ps);

private:
	ID3D11Buffer* matrixBuffer;
	ID3D11SamplerState* sampleStateClamp;
	ID3D11SamplerState* sampleStateWrap;
	ID3D11Buffer* lightPositionBuffer;
	ID3D11Buffer* lightBuffer;
};