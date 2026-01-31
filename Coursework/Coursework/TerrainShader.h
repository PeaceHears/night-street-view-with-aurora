#pragma once

#include "DXF.h"
#include "Constants.h"

using namespace std;
using namespace DirectX;

class TerrainShader : public BaseShader
{
private:
	struct MultipleLightColourBufferType
	{
		XMFLOAT4 multipleLightDiffuseColours[Coursework::Constants::STREET_LAMP_COUNT];
	};

	struct MultipleLightPositionBufferType
	{
		XMFLOAT4 multipleLightPositions[Coursework::Constants::STREET_LAMP_COUNT];
	};

public:
	TerrainShader(ID3D11Device* device, HWND hwnd);
	~TerrainShader();

	void setShaderParameters(ID3D11DeviceContext* deviceContext,
		const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ID3D11ShaderResourceView* texture, 
		XMFLOAT4 lightDiffuseColours[Coursework::Constants::STREET_LAMP_COUNT], XMFLOAT4 lightPositions[Coursework::Constants::STREET_LAMP_COUNT]);

private:
	void initShader(const wchar_t* cs, const wchar_t* ps);

private:
	ID3D11Buffer* matrixBuffer;
	ID3D11SamplerState* sampleState;
	ID3D11Buffer* multipleLightColourBuffer;
	ID3D11Buffer* multipleLightPositionBuffer;
};

