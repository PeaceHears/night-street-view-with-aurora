#include "Aurora.h"
#include "d3d11.h"
#include "AuroraShader.h"
#include "Wave.h"

Aurora::Aurora(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, ID3D11ShaderResourceView* _texture) :
	PlaneMesh(_device, _deviceContext)
{
	rotation = XMFLOAT3(0.0f, -90.0f, 0.0f);
	scale = XMFLOAT3(1.0f, 0.4f, 1.0f);
	position = XMFLOAT3(-64.0f, -1.0f, 100.0f);

	deviceContext = _deviceContext;
	texture = _texture;

	createWave();
}

Aurora::~Aurora()
{

}

void Aurora::createWave()
{
	wave = new Wave();
	wave->setSineFrequency(2.0f);
	wave->setSineAmplitude(0.8f);
	wave->setCosineFrequency(0.1f);
	wave->setCosineAmplitude(0.1f);
	wave->setSpeed(0.5f);
}

void Aurora::render(const XMFLOAT3& cameraPosition, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	AuroraShader* auroraShader, const float screenSizeWidth, const float screenSizeHeight, 
	const bool isAuroraEffectsOff)
{
	const float rotationRadianX = XMConvertToRadians(rotation.x);
	const float rotationRadianY = XMConvertToRadians(rotation.y);
	const float rotationRadianZ = XMConvertToRadians(rotation.z);

	const float positionX = cameraPosition.x + position.x;
	const float positionY = cameraPosition.y + position.y;
	const float positionZ = cameraPosition.z + position.z;

	XMMATRIX rotationRPY = XMMatrixRotationRollPitchYaw(rotationRadianY, rotationRadianX, rotationRadianZ);
	XMMATRIX scaling = XMMatrixScaling(scale.x, scale.y, scale.z);
	XMMATRIX translation = XMMatrixTranslation(positionX, positionY, positionZ);
	XMMATRIX worldMatrix = rotationRPY * scaling * translation;

	sendData(deviceContext);
	auroraShader->setShaderParameters(deviceContext,
		worldMatrix, viewMatrix, projectionMatrix,
		texture, wave, isAuroraEffectsOff);
	auroraShader->render(deviceContext, getIndexCount());
}

void Aurora::addImGui()
{
	ImGui::SliderFloat("Aurora X Rot", &rotation.x, 0, 360);
	ImGui::SliderFloat("Aurora Y Rot", &rotation.y, 0, 360);
	ImGui::SliderFloat("Aurora Z Rot", &rotation.z, 0, 360);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Aurora X Scale", &scale.x, 0, 1);
	ImGui::SliderFloat("Aurora Y Scale", &scale.y, 0, 1);
	ImGui::SliderFloat("Aurora Z Scale", &scale.z, 0, 1);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Aurora X Pos", &position.x, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Aurora Y Pos", &position.y, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Aurora Z Pos", &position.z, -100, 100, "%.3f", 5.f);

	ImGui::Dummy(ImVec2(5.0f, 10.0f));

	float waveSineFrequency = wave->getSineFrequency();
	float waveSineAmplitude = wave->getSineAmplitude();
	float waveCosineFrequency = wave->getCosineFrequency();
	float waveCosineAmplitude = wave->getCosineAmplitude();
	float waveSpeed = wave->getSpeed();

	const float min = 0;
	const float max = 10;

	if (ImGui::SliderFloat("Aurora Wave Sine Frequency", &waveSineFrequency, min, max))
	{
		wave->setSineFrequency(waveSineFrequency);
	}

	if (ImGui::SliderFloat("Aurora Wave Sine Amplitude", &waveSineAmplitude, min, max))
	{
		wave->setSineAmplitude(waveSineAmplitude);
	}

	if (ImGui::SliderFloat("Aurora Wave Cosine Frequency", &waveCosineFrequency, min, max))
	{
		wave->setCosineFrequency(waveCosineFrequency);
	}

	if (ImGui::SliderFloat("Aurora Wave Cosine Amplitude", &waveCosineAmplitude, min, max))
	{
		wave->setCosineAmplitude(waveCosineAmplitude);
	}

	if (ImGui::SliderFloat("Aurora Wave Speed", &waveSpeed, min, max))
	{
		wave->setSpeed(waveSpeed);
	}
}