#pragma once

#include "DXF.h"

class SpotlightShader;
class Spotlight;

class Crosswalk : public PlaneMesh
{
public:
	Crosswalk(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, ID3D11ShaderResourceView* _texture);
	~Crosswalk();

	void render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		SpotlightShader* spotlightShader);
	void addImGui();

private:
	XMFLOAT3 scale;
	XMFLOAT3 position;

	XMFLOAT3 carSpotlightAttenuation;
	float carSpotlightRange;
	float carSpotlightCone;

	ID3D11DeviceContext* deviceContext = nullptr;
	ID3D11ShaderResourceView* texture = nullptr;

	Spotlight* carSpotlight;

	void createCarSpotlight();
};

