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

		if (_config.type == TextureWritableType_DepthBuffer)
		{
			const D3D11_TEXTURE2D_DESC DESC
			{
				.Width = static_cast<UINT>(_config.textureSize.x),
				.Height = static_cast<UINT>(_config.textureSize.y),
				.MipLevels = 1,
				.ArraySize = 1,
				.Format = DXGI_FORMAT_D24_UNORM_S8_UINT,  // 深度フォーマット
				.SampleDesc =
				{
					.Count = 1,
					.Quality = 0
				},
				.Usage = D3D11_USAGE_DEFAULT,
				.BindFlags = D3D11_BIND_DEPTH_STENCIL,
				.CPUAccessFlags = 0,
				.MiscFlags = 0,
			};
			hResult = _pDevice->CreateTexture2D(&DESC, nullptr, _out.pTexture.GetAddressOf());
			VCU_ASSERT(SUCCEEDED(hResult) && "深度バッファの作成に失敗");
			if (FAILED(hResult))
			{
				return false;
			}

			hResult = _pDevice->CreateDepthStencilView(
				_out.pTexture.Get(),
				nullptr,
				_out.pDSV.GetAddressOf());
			if (FAILED(hResult))
			{
				VCU_ASSERT(SUCCEEDED(hResult) && "深度バッファビューの作成に失敗");
				return false;
			}
		}
		else
		{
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
		}
		_out.imageSize = _config.textureSize;
		return true;
	});
}
