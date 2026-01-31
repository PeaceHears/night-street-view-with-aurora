#include "CarShader.h"
#include "Light.h"
#include "Spotlight.h"

CarShader::CarShader(ID3D11Device* device, HWND hwnd) : BaseShader(device, hwnd)
{
	initShader(L"car_vs.cso", L"car_ps.cso");
}


CarShader::~CarShader()
{
	// Release the sampler state.
	if (sampleState)
	{
		sampleState->Release();
		sampleState = 0;
	}

	// Release the matrix constant buffer.
	if (matrixBuffer)
	{
		matrixBuffer->Release();
		matrixBuffer = 0;
	}

	// Release the layout.
	if (layout)
	{
		layout->Release();
		layout = 0;
	}

	//Release base shader components
	BaseShader::~BaseShader();
}

void CarShader::initShader(const wchar_t* vsFilename, const wchar_t* psFilename)
{
	D3D11_BUFFER_DESC matrixBufferDesc;
	D3D11_SAMPLER_DESC samplerDesc;
	D3D11_BUFFER_DESC headLightBufferDesc;
	D3D11_BUFFER_DESC cameraBufferDesc;

	// Load (+ compile) shader files
	loadVertexShader(vsFilename);
	loadPixelShader(psFilename);

	// Setup the description of the dynamic matrix constant buffer that is in the vertex shader.
	matrixBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	matrixBufferDesc.ByteWidth = sizeof(MatrixBufferType);
	matrixBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	matrixBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	matrixBufferDesc.MiscFlags = 0;
	matrixBufferDesc.StructureByteStride = 0;
	renderer->CreateBuffer(&matrixBufferDesc, NULL, &matrixBuffer);

	// Create a texture sampler state description.
	samplerDesc.Filter = D3D11_FILTER_ANISOTROPIC;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.MipLODBias = 0.0f;
	samplerDesc.MaxAnisotropy = 1;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
	samplerDesc.MinLOD = 0;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
	renderer->CreateSamplerState(&samplerDesc, &sampleState);

	headLightBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	headLightBufferDesc.ByteWidth = sizeof(HeadLightBufferType);
	headLightBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	headLightBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	headLightBufferDesc.MiscFlags = 0;
	headLightBufferDesc.StructureByteStride = 0;
	renderer->CreateBuffer(&headLightBufferDesc, NULL, &headLightBuffer);

	cameraBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	cameraBufferDesc.ByteWidth = sizeof(CameraBufferType);
	cameraBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	cameraBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	cameraBufferDesc.MiscFlags = 0;
	cameraBufferDesc.StructureByteStride = 0;
	renderer->CreateBuffer(&cameraBufferDesc, NULL, &cameraBuffer);
}

void CarShader::setShaderParameters(ID3D11DeviceContext* deviceContext,
	const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	ID3D11ShaderResourceView* texture,
	Spotlight* headLights[Coursework::Constants::CAR_HEADLIGHT_COUNT], const XMFLOAT3& cameraPosition)
{
	HRESULT result;
	D3D11_MAPPED_SUBRESOURCE mappedResource;
	MatrixBufferType* dataPtr;

	XMMATRIX tworld, tview, tproj;

	// Transpose the matrices to prepare them for the shader.
	tworld = XMMatrixTranspose(worldMatrix);
	tview = XMMatrixTranspose(viewMatrix);
	tproj = XMMatrixTranspose(projectionMatrix);
	result = deviceContext->Map(matrixBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
	dataPtr = (MatrixBufferType*)mappedResource.pData;
	dataPtr->world = tworld;// worldMatrix;
	dataPtr->view = tview;
	dataPtr->projection = tproj;
	deviceContext->Unmap(matrixBuffer, 0);
	deviceContext->VSSetConstantBuffers(0, 1, &matrixBuffer);

	int headLightIndex = 0;

	HeadLightBufferType* headLightPtr;
	deviceContext->Map(headLightBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
	headLightPtr = (HeadLightBufferType*)mappedResource.pData;

	while (headLightIndex < Coursework::Constants::CAR_HEADLIGHT_COUNT)
	{
		auto* headLightSpotlight = headLights[headLightIndex];
		auto& headLight = headLightSpotlight->getLight();

		XMFLOAT3 headLightDirection = headLight.getDirection();
		XMFLOAT3 headLightPosition = headLight.getPosition();

		headLightPtr->colours[headLightIndex] = headLight.getDiffuseColour();
		headLightPtr->directions[headLightIndex] = XMFLOAT4(headLightDirection.x, headLightDirection.y, headLightDirection.z, 1.0f);
		headLightPtr->positions[headLightIndex] = XMFLOAT4(headLightPosition.x, headLightPosition.y, headLightPosition.z, 1.0f);
		headLightPtr->ranges[headLightIndex] = XMFLOAT4(headLightSpotlight->getRange(), 1.0f, 1.0f, 1.0f);
		headLightPtr->angles[headLightIndex] = XMFLOAT4(headLightSpotlight->getCone(), 1.0f, 1.0f, 1.0f);
		headLightPtr->ambientIntensities[headLightIndex] = XMFLOAT4(headLightSpotlight->getAmbientIntensity(), 1.0f, 1.0f, 1.0f);
		headLightPtr->specularPowers[headLightIndex] = XMFLOAT4(headLight.getSpecularPower(), 1.0f, 1.0f, 1.0f);

		headLightIndex++;
	}

	deviceContext->Unmap(headLightBuffer, 0);
	deviceContext->PSSetConstantBuffers(0, 1, &headLightBuffer);

	CameraBufferType* cameraPtr;
	deviceContext->Map(cameraBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
	cameraPtr = (CameraBufferType*)mappedResource.pData;
	cameraPtr->position = cameraPosition;
	deviceContext->Unmap(cameraBuffer, 0);
	deviceContext->PSSetConstantBuffers(1, 1, &cameraBuffer);

	// Set shader texture resource in the pixel shader.
	deviceContext->PSSetShaderResources(0, 1, &texture);
	deviceContext->PSSetSamplers(0, 1, &sampleState);
}
