#include "House.h"
#include "d3d11.h"
#include "ShadowShader.h"
#include "Constants.h"

House::House(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, 
	ID3D11ShaderResourceView* _texture, const std::string& _file) :
	AModel(_device, _file)
{
	rotation = XMFLOAT3(0.0f, 90.0f, 0.0f);
	position = XMFLOAT3(-9.0f, -4.0f, 8.0f);

	deviceContext = _deviceContext;

	texture = _texture;
}

House::~House()
{

}

void House::render(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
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
	XMMATRIX modelTranslation = XMMatrixTranslation(position.x, position.y, position.z);
	XMMATRIX modelWorldMatrix = modelRotation * modelTranslation;

	sendData(deviceContext);
	shadowShader->setShaderParameters(deviceContext,
		modelWorldMatrix, viewMatrix, projectionMatrix,
		texture, depthMapSRV, light);
	shadowShader->render(deviceContext, getIndexCount());
}