#include "PointLight.h"

PointLight::PointLight()
{
	intensity = 0.0f;
	range = 0.0f;

	light = nullptr;
}

PointLight::~PointLight()
{
	if (light)
	{
		delete light;
		light = nullptr;
	}
}

void PointLight::setLight(Light& _light)
{
	light = &_light;
}

void PointLight::setRange(const float _range)
{
	range = _range;
}

void PointLight::setIntensity(const float _intensity)
{
	intensity = _intensity;
}

Light& PointLight::getLight()
{
	return *light;
}

float PointLight::getRange()
{
	return range;
}

float PointLight::getIntensity()
{
	return intensity;
}