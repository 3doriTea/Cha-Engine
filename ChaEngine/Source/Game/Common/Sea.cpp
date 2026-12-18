#include "pch\pch.h"
#include "Sea.h"

void Sea::Start()
{
	surfacePlane.SetResolution(256);
	surfacePlane.SetScale(Vec3{ 100, 10, 100 });
	surfacePlane.Regenerate();
}

void Sea::Draw()
{


	Dx11Manager& dx11 = Get<Dx11Manager>();

	//dx11.SetMaterial(transform.GetMaterial());
	//dx11.SetMaterial(commonResource.material);

	/*dx11.Ref([this]
	(const ComPtr<ID3D11Device>& _pDevice, const ComPtr<ID3D11DeviceContext>& _pContext)
	{
		HRESULT hResult{};

		ComPtr<ID3D11Resource> sourceResource{};
		D3D11_RESOURCE_DIMENSION dim = D3D11_RESOURCE_DIMENSION_UNKNOWN;
		sourceResource->GetType(&dim);
		if (dim != D3D11_RESOURCE_DIMENSION_TEXTURE2D)
		{
			return hResult;
		}

		ComPtr<ID3D11Texture2D> sourceTexture{};
		hResult = sourceResource.As(&sourceTexture);
		if (FAILED(hResult))
		{
			VCU_ASSERT(SUCCEEDED(hResult) && "深度バッファの作成に失敗");
			return hResult;
		}

	});*/

	dx11.SetShader(shaderMain);
	dx11.SetSurface(surface);
	dx11.SetTexture(textureNormal);

	dx11.SetTexture(textureWaveInput, 2);

	// スワップする
	if (swaped)
	{
		swaped = !swaped;
	}
	dx11.SetTexture(textureWavePrev, 3);
	dx11.SetTexture(textureWavePrevPrev, 4);

	dx11.Draw();
}
