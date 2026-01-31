#include "Spotlight.h"

Spotlight::Spotlight()
{
	attenuation = XMFLOAT3(0.0f, 0.0f, 0.0f);
	range = 0.0f;
	cone = 0.0f;
	ambientIntensity = 0.0f;

	light = nullptr;
}

Spotlight::~Spotlight()
{
	if (light)
	{
		delete light;
		light = nullptr;
	}
}

void Spotlight::setLight(Light& _light)
{
	light = &_light;
}

void Spotlight::setAttenuation(const XMFLOAT3 _attenuation)
{
	attenuation = _attenuation;
}

void Spotlight::setRange(const float _range)
{
	range = _range;
}

void Spotlight::setCone(const float _cone)
{
	cone = _cone;
}

void Spotlight::setAmbientIntensity(const float _ambientIntensity)
{
	ambientIntensity = _ambientIntensity;
}

Light& Spotlight::getLight()
{
	return *light;
}

XMFLOAT3 Spotlight::getAttenuation()
{
	return attenuation;
}

float Spotlight::getRange()
{
	return range;
}

float Spotlight::getCone()
{
	return cone;
}

float Spotlight::getAmbientIntensity()
{
	return ambientIntensity;
}
