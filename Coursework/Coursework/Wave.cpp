#include "Wave.h"

Wave::Wave()
{

}

Wave::~Wave()
{

}

void Wave::setTime(const float _time)
{
	time = _time;
}

void Wave::setSineFrequency(const float _sineFrequency)
{
	sineFrequency = _sineFrequency;
}

void Wave::setSineAmplitude(const float _sineAmplitude)
{
	sineAmplitude = _sineAmplitude;
}

void Wave::setCosineFrequency(const float _cosineFrequency)
{
	cosineFrequency = _cosineFrequency;
}

void Wave::setCosineAmplitude(const float _cosineAmplitude)
{
	cosineAmplitude = _cosineAmplitude;
}

void Wave::setSpeed(const float _speed)
{
	speed = _speed;
}
