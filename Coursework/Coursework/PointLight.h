#pragma once

#include <directxmath.h>

using namespace DirectX;
class Light;

class PointLight
{
public:
	PointLight();
	~PointLight();

	void setLight(Light& _light);
	void setIntensity(const float _intensity);
	void setRange(const float _range);

	Light& getLight();
	float getIntensity();
	float getRange();

protected:
	float intensity;
	float range;

	Light* light;
};

