#include "StreetLamp.h"
#include "d3d11.h"
#include "ShadowShader.h"
#include "Constants.h"

StreetLamp::StreetLamp(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, 
	ID3D11ShaderResourceView* _texture, const std::string& _file) :
	AModel(_device, _file)
{
	rotation = XMFLOAT3(0.0f, 90.0f, 0.0f);
	scale = XMFLOAT3(0.1f, 0.1f, 0.1f);
	position = XMFLOAT3(-6.0f, -5.05f, 8.0f);

	deviceContext = _deviceContext;

	texture = _texture;
}

StreetLamp::~StreetLamp()
{

}

void StreetLamp::render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	ShadowShader* shadowShader, ID3D11ShaderResourceView* depthMapSRV, Light* light,
	const float rotationX, const float positionX, const float positionZ)
{
	rotation.x = rotationX;
	position.x = positionX;
	position.z = positionZ;

	const float rotationRadianX = XMConvertToRadians(rotation.x);
	const float rotationRadianY = XMConvertToRadians(rotation.y);
	const float rotationRadianZ = XMConvertToRadians(rotation.z);

	XMMATRIX modelRotation = XMMatrixRotationRollPitchYaw(rotationRadianY, rotationRadianX, rotationRadianZ);
	XMMATRIX modelScaling = XMMatrixScaling(scale.x, scale.y, scale.z);
	XMMATRIX modelTranslation = XMMatrixTranslation(position.x, position.y, position.z);
	XMMATRIX modelWorldMatrix = modelRotation * modelScaling * modelTranslation;

	sendData(deviceContext);
	shadowShader->setShaderParameters(deviceContext,
		modelWorldMatrix, viewMatrix, projectionMatrix,
		texture, depthMapSRV, light);
	shadowShader->render(deviceContext, getIndexCount());
}