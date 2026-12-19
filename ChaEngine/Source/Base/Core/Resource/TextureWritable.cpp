#include "pch\pch.h"
#include "TextureWritable.h"
#include <Base/ManagerRegistry.h>
#include <Base/Manager/Dx11Manager.h>

bool cha::TextureWritableRegistry::TryLoad(TextureWritableLoadConfig&& _config, TextureWritableResource& _out)
{
	return ManagerRegistry::Ref<Dx11Manager>().Ref(
		[&_out, &_config](const ComPtr<ID3D11Device>& _pDevice)
	{
		HRESULT hResult{};

		D3D11_TEXTURE2D_DESC texDesc = {};
		texDesc.Width = static_cast<UINT> (_config.textureSize.x);
		texDesc.Height = static_cast<UINT>(_config.textureSize.y);
		texDesc.MipLevels = 1;
		texDesc.ArraySize = 1;
		texDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		texDesc.SampleDesc.Count = 1;
		texDesc.Usage = D3D11_USAGE_DEFAULT;
		texDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;

		hResult = _pDevice->CreateTexture2D(&texDesc, nullptr, _out.pTexture.GetAddressOf());
		VCU_ASSERT(SUCCEEDED(hResult) && "テクスチャの作成に失敗");
		if (FAILED(hResult))
		{
			return false;
		}
		
		hResult = _pDevice->CreateRenderTargetView(_out.pTexture.Get(), nullptr, _out.pRTV.GetAddressOf());
		VCU_ASSERT(SUCCEEDED(hResult) && "レンダーターゲットビューの作成に失敗");
		if (FAILED(hResult))
		{
			return false;
		}
		
		hResult = _pDevice->CreateShaderResourceView(_out.pTexture.Get(), nullptr, _out.pSRV.GetAddressOf());
		VCU_ASSERT(SUCCEEDED(hResult) && "シェーダーリソースビューの作成に失敗");
		if (FAILED(hResult))
		{
			return false;
		}

		_out.samplerDesc = _config.samplerDesc;
		hResult = _pDevice->CreateSamplerState(&_out.samplerDesc, _out.pSamplerState.GetAddressOf());
		VCU_ASSERT(SUCCEEDED(hResult) && "サンプラーの作成に失敗");
		if (FAILED(hResult))
		{
			return false;
		}
		_out.imageSize = _config.textureSize;
		return true;
	});
}
