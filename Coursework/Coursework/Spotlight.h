#pragma once

#include <directxmath.h>

using namespace DirectX;
class Light;

class Spotlight
{
public:
	Spotlight();
	~Spotlight();

	void setLight(Light& _light);
	void setAttenuation(const XMFLOAT3 _attenuation);
	void setRange(const float _range);
	void setCone(const float _cone);
	void setAmbientIntensity(const float _ambientIntensity);

	Light& getLight();
	XMFLOAT3 getAttenuation();
	float getRange();
	float getCone();
	float getAmbientIntensity();

protected:
	XMFLOAT3 attenuation;
	float range;
	float cone;
	float ambientIntensity;

	Light* light;
};

