#include "Moon.h"
#include "d3d11.h"
#include "MoonShader.h"

Moon::Moon(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, ID3D11ShaderResourceView* _texture) :
	SphereMesh(_device, _deviceContext)
{
	scale = XMFLOAT3(5.0f, 5.0f, 5.0f);
	position = XMFLOAT3(60.0f, 30.0f, 100.0f);

	deviceContext = _deviceContext;
	texture = _texture;

	createLight();
}

Moon::~Moon()
{

}

void Moon::createLight()
{
	light = new Light();
	light->setAmbientColour(0.3f, 0.3f, 0.3f, 1.0f);
	light->setDiffuseColour(1.0f, 1.0f, 1.0f, 1.0f);
	light->setDirection(1.0f, 1.0f, 1.0f);
}

void Moon::render(const XMFLOAT3& cameraPosition, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	MoonShader* moonShader)
{
	const float positionX = cameraPosition.x + position.x;
	const float positionY = cameraPosition.y + position.y;
	const float positionZ = cameraPosition.z + position.z;

	XMMATRIX scaling = XMMatrixScaling(scale.x, scale.y, scale.z);
	XMMATRIX translation = XMMatrixTranslation(positionX, positionY, positionZ);
	XMMATRIX worldMatrix = scaling * translation;

	sendData(deviceContext);
	moonShader->setShaderParameters(deviceContext,
		worldMatrix, viewMatrix, projectionMatrix,
		texture, light);
	moonShader->render(deviceContext, getIndexCount());
}

void Moon::addImGui()
{
	ImGui::SliderFloat("Moon X Scale", &scale.x, 0, 10);
	ImGui::SliderFloat("Moon Y Scale", &scale.y, 0, 10);
	ImGui::SliderFloat("Moon Z Scale", &scale.z, 0, 10);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	ImGui::SliderFloat("Moon X Pos", &position.x, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Moon Y Pos", &position.y, -100, 100, "%.3f", 5.f);
	ImGui::SliderFloat("Moon Z Pos", &position.z, -100, 100, "%.3f", 5.f);

	ImGui::Dummy(ImVec2(5.0f, 5.0f));

	auto lightDirection = light->getDirection();

	if (ImGui::SliderFloat("Moon Light X Dir", &lightDirection.x, -1, 1) ||
		ImGui::SliderFloat("Moon Light Y Dir", &lightDirection.y, -1, 1) ||
		ImGui::SliderFloat("Moon Light Z Dir", &lightDirection.z, -1, 1))
	{
		light->setDirection(lightDirection.x, lightDirection.y, lightDirection.z);
	}
}