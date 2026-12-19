#pragma once
#include "ResourceRegistryBase.h"

namespace cha
{
	/// @brief デフォルトのサンプラー設定
	constexpr D3D11_SAMPLER_DESC DEFAULT_SAMPER_DESC_WRITABLE{
		.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT,
		.AddressU = D3D11_TEXTURE_ADDRESS_WRAP,
		.AddressV = D3D11_TEXTURE_ADDRESS_WRAP,
		.AddressW = D3D11_TEXTURE_ADDRESS_WRAP,
		.MipLODBias = {},
		.MaxAnisotropy = {},
		.ComparisonFunc = D3D11_COMPARISON_NEVER,
		.BorderColor = {},
		.MinLOD = 0,
		.MaxLOD = 0,
	};

	/// @brief テクスチャリソース
	struct TextureWritableResource
	{
		ComPtr<ID3D11SamplerState> pSamplerState{};  ///< サンプラーステート
		ComPtr<ID3D11ShaderResourceView> pSRV{};     ///< シェーダリソースビュー
		ComPtr<ID3D11RenderTargetView> pRTV{};       ///< レンダーターゲットビュー
		ComPtr<ID3D11Texture2D> pTexture{};          ///< テクスチャ本体
		ComPtr<ID3D11DepthStencilView> pDSV{};       ///< 深度ステンシルビュー
		Vec2 imageSize{};
		D3D11_SAMPLER_DESC samplerDesc{};
		inline HashValue GetHash() const
		{
			return 0;
		}
	};

	/// @brief テクスチャの種類
	using TextureWritableType = uint32_t;
	/// @brief テクスチャの種類
	enum TextureWritableType_ : TextureWritableType
	{
		TextureWritableType_Standard,        ///< ただのテクスチャ
		TextureWritableType_DepthBuffer,     ///< 深度バッファ
	};

	/// @brief テクスチャの読み込み設定
	struct TextureWritableLoadConfig
	{
		TextureWritableLoadConfig(
			const Vec2Int _size,
			const D3D11_SAMPLER_DESC _samplerDesc = DEFAULT_SAMPER_DESC_WRITABLE,
			const TextureWritableType _type = TextureWritableType_Standard,
			const DXGI_FORMAT _format = DXGI_FORMAT_R8G8B8A8_UNORM) :
			textureSize{ _size },
			samplerDesc{ _samplerDesc },
			type{ _type },
			format{ _format }
		{
		}

		HashValue GetHash() const
		{
			return 0;
		}

		D3D11_SAMPLER_DESC samplerDesc{ DEFAULT_SAMPER_DESC_WRITABLE };
		Vec2 textureSize{};                    ///< テクスチャのサイズ
		TextureWritableType type{};    ///< テクスチャのタイプ
		DXGI_FORMAT format{};
	};

	/// @brief テクスチャリソースを格納するやつ
	class TextureWritableRegistry : public ResourceRegistryBase<TextureWritableResource, TextureWritableLoadConfig>
	{
	public:
		/// @brief コンストラクタ
		TextureWritableRegistry() = default;
		/// @brief デストラクタ
		~TextureWritableRegistry() = default;

		/// @brief テクスチャリソースを試しに読み込む
		/// @param _config テクスチャリソースの読み込み設定
		/// @param _out テクスチャリソースの出力先参照ポインタ
		/// @return 読み込みに成功 true / false
		bool TryLoad(TextureWritableLoadConfig&& _config, TextureWritableResource& _out) override;
	};

	/// @brief 型トレイツ: テクスチャ
	template <> struct ResourceTraits<ResourceType::TextureWritable>
	{
		using DataT = TextureWritableResource;
		using RegistryT = TextureWritableRegistry;
		using LoadConfigT = TextureWritableLoadConfig;
	};
}  // namespace cha
