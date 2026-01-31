#include "Star.h"
#include "d3d11.h"
#include "TwinkleShader.h"

Star::Star(ID3D11Device* _device, ID3D11DeviceContext* _deviceContext, ID3D11ShaderResourceView* _texture) :
	TriangleMesh(_device, _deviceContext)
{
	deviceContext = _deviceContext;
	texture = _texture;

	calculateRandomPosition();
}

Star::~Star()
{

}

void Star::calculateRandomPosition()
{
	//TODO: If I set 200.0f, it behaves weird, seems like there is a black hole at the middle
	const float positionZ = 100.0f;
	const int minPositionX = -80;
	const int maxPositionX = 60;
	const int minPositionY = 0;
	const int maxPositionY = 50;

	const int randomPositionX = minPositionX + rand() % (maxPositionX - minPositionX + 1);
	const int randomPositionY = minPositionY + rand() % (maxPositionY - minPositionY + 1);

	position = XMFLOAT3(randomPositionX, randomPositionY, positionZ);
}

void Star::render(const XMFLOAT3& cameraPosition, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	TwinkleShader* twinkleShader, const float time, const float screenSizeWidth, const float screenSizeHeight,
	const bool isStarEffectsOff)
{
	const float positionX = cameraPosition.x + position.x;
	const float positionY = cameraPosition.y + position.y;
	const float positionZ = cameraPosition.z + position.z;

	XMMATRIX scaling = XMMatrixScaling(0.5f, 0.5f, 0.5f);
	XMMATRIX translation = XMMatrixTranslation(positionX, positionY, positionZ);
	XMMATRIX worldMatrix = scaling * translation;

	sendData(deviceContext);
	twinkleShader->setShaderParameters(deviceContext,
		worldMatrix, viewMatrix, projectionMatrix, 
		texture, time, screenSizeWidth, screenSizeHeight, isStarEffectsOff);
	twinkleShader->render(deviceContext, getIndexCount());
}