#pragma once

#include "DXF.h"
#include "Constants.h"

using namespace std;
using namespace DirectX;

class Spotlight;

class CarShader : public BaseShader
{
private:
	struct HeadLightBufferType
	{
		//XMFLOAT4 colours[Coursework::Constants::CAR_HEADLIGHT_COUNT];
		//XMFLOAT4 directions[Coursework::Constants::CAR_HEADLIGHT_COUNT];
		//XMFLOAT4 positions[Coursework::Constants::CAR_HEADLIGHT_COUNT];

		XMFLOAT4 colours[Coursework::Constants::CAR_HEADLIGHT_COUNT]; // Color of the headlight
		XMFLOAT4 directions[Coursework::Constants::CAR_HEADLIGHT_COUNT]; // Normalized direction of the 
		XMFLOAT4 positions[Coursework::Constants::CAR_HEADLIGHT_COUNT]; // Headlight position in world space
		XMFLOAT4 ranges[Coursework::Constants::CAR_HEADLIGHT_COUNT]; // Maximum range of the headlight
		XMFLOAT4 angles[Coursework::Constants::CAR_HEADLIGHT_COUNT]; // Spotlight cone angle in degrees
		XMFLOAT4 ambientIntensities[Coursework::Constants::CAR_HEADLIGHT_COUNT]; // Ambient light intensity
		XMFLOAT4 specularPowers[Coursework::Constants::CAR_HEADLIGHT_COUNT]; // Specular shininess factor
	};

	struct CameraBufferType
	{
		XMFLOAT3 position;
		float padding;
	};

public:
	CarShader(ID3D11Device* device, HWND hwnd);
	~CarShader();

	void setShaderParameters(ID3D11DeviceContext* deviceContext,
		const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ID3D11ShaderResourceView* texture,
		Spotlight* headLights[Coursework::Constants::CAR_HEADLIGHT_COUNT], const XMFLOAT3& cameraPosition);

private:
	void initShader(const wchar_t* cs, const wchar_t* ps);

private:
	ID3D11Buffer* matrixBuffer;
	ID3D11SamplerState* sampleState;
	ID3D11Buffer* headLightBuffer;
	ID3D11Buffer* cameraBuffer;
};

