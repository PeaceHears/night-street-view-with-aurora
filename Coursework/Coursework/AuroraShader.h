#pragma once

#include "DXF.h"
#include "Constants.h"

using namespace std;
using namespace DirectX;

class Wave;

class AuroraShader : public BaseShader
{
private:
	struct WaveBufferType
	{
		float time;
		float sineFrequency;
		float sineAmplitude;
		float cosineFrequency;
		float cosineAmplitude;
		float speed;
		int isAuroraEffectsOff;
		float padding;
	};

public:
	AuroraShader(ID3D11Device* device, HWND hwnd);
	~AuroraShader();

	void setShaderParameters(ID3D11DeviceContext* deviceContext,
		const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ID3D11ShaderResourceView* texture, Wave* wave, const bool isAuroraEffectsOff);

private:
	void initShader(const wchar_t* cs, const wchar_t* ps);

private:
	ID3D11Buffer* matrixBuffer;
	ID3D11SamplerState* sampleState;
	ID3D11Buffer* waveBuffer;
};

