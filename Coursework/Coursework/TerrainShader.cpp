#include "TerrainShader.h"

TerrainShader::TerrainShader(ID3D11Device* device, HWND hwnd) : BaseShader(device, hwnd)
{
	initShader(L"terrain_vs.cso", L"terrain_ps.cso");
}


TerrainShader::~TerrainShader()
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

void TerrainShader::initShader(const wchar_t* vsFilename, const wchar_t* psFilename)
{
	D3D11_BUFFER_DESC matrixBufferDesc;
	D3D11_SAMPLER_DESC samplerDesc;
	D3D11_BUFFER_DESC multipleLightPositionBufferDesc;
	D3D11_BUFFER_DESC multipleLightColourBufferDesc;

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

	multipleLightPositionBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	multipleLightPositionBufferDesc.ByteWidth = sizeof(MultipleLightPositionBufferType);
	multipleLightPositionBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	multipleLightPositionBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	multipleLightPositionBufferDesc.MiscFlags = 0;
	multipleLightPositionBufferDesc.StructureByteStride = 0;
	renderer->CreateBuffer(&multipleLightPositionBufferDesc, NULL, &multipleLightPositionBuffer);

	multipleLightColourBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	multipleLightColourBufferDesc.ByteWidth = sizeof(MultipleLightColourBufferType);
	multipleLightColourBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	multipleLightColourBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	multipleLightColourBufferDesc.MiscFlags = 0;
	multipleLightColourBufferDesc.StructureByteStride = 0;
	renderer->CreateBuffer(&multipleLightColourBufferDesc, NULL, &multipleLightColourBuffer);
}

void TerrainShader::setShaderParameters(ID3D11DeviceContext* deviceContext,
	const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	ID3D11ShaderResourceView* texture, 
	XMFLOAT4 lightDiffuseColours[Coursework::Constants::STREET_LAMP_COUNT], XMFLOAT4 lightPositions[Coursework::Constants::STREET_LAMP_COUNT])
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

	MultipleLightPositionBufferType* lightPositionPtr;
	deviceContext->Map(multipleLightPositionBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
	lightPositionPtr = (MultipleLightPositionBufferType*)mappedResource.pData;

	int lightIndex = 0;

	while (lightIndex < Coursework::Constants::STREET_LAMP_COUNT)
	{
		lightPositionPtr->multipleLightPositions[lightIndex] = lightPositions[lightIndex];
		lightIndex++;
	}

	deviceContext->Unmap(multipleLightPositionBuffer, 0);
	deviceContext->VSSetConstantBuffers(1, 1, &multipleLightPositionBuffer);

	MultipleLightColourBufferType* lightDiffuseColourPtr;
	deviceContext->Map(multipleLightColourBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
	lightDiffuseColourPtr = (MultipleLightColourBufferType*)mappedResource.pData;

	lightIndex = 0;

	while (lightIndex < Coursework::Constants::STREET_LAMP_COUNT)
	{
		lightDiffuseColourPtr->multipleLightDiffuseColours[lightIndex] = lightDiffuseColours[lightIndex];
		lightIndex++;
	}

	deviceContext->Unmap(multipleLightColourBuffer, 0);
	deviceContext->PSSetConstantBuffers(0, 1, &multipleLightColourBuffer);

	// Set shader texture resource in the pixel shader.
	deviceContext->PSSetShaderResources(0, 1, &texture);
	deviceContext->PSSetSamplers(0, 1, &sampleState);
}
