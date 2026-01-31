#pragma once

class Wave
{
public:
	Wave();
	~Wave();

	void setTime(const float _time);
	void setSineFrequency(const float _sineFrequency);
	void setSineAmplitude(const float _sineAmplitude);
	void setCosineFrequency(const float _sineFrequency);
	void setCosineAmplitude(const float _sineAmplitude);
	void setSpeed(const float _speed);

	float getTime() { return time; }
	float getSineFrequency() { return sineFrequency; }
	float getCosineAmplitude() { return sineAmplitude; }
	float getCosineFrequency() { return cosineFrequency; }
	float getSineAmplitude() { return cosineAmplitude; }
	float getSpeed() { return speed; }

private:
	float time = 0.0f;
	float sineFrequency = 0.0f;
	float sineAmplitude = 0.0f;
	float cosineFrequency = 0.0f;
	float cosineAmplitude = 0.0f;
	float speed = 0.0f;
};

