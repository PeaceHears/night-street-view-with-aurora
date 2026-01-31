#pragma once

#include "DXF.h"
#include "Constants.h"

class CarShader;
class Spotlight;

class Car : public AModel
{
public:
	Car(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext,
		ID3D11ShaderResourceView* _texture, const std::string& _file);
	~Car();

	void render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		CarShader* carShader, const XMFLOAT3& cameraPosition);
	void addImGui();

private:
	XMFLOAT3 rotation;
	XMFLOAT3 scale;
	XMFLOAT3 position;

	ID3D11DeviceContext* deviceContext = nullptr;
	ID3D11ShaderResourceView* texture = nullptr;

	Spotlight* headLights[Coursework::Constants::CAR_HEADLIGHT_COUNT];

	void createHeadlights();
};

