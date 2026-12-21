#pragma once
#include "ResourceRegistryBase.h"

namespace cha
{
	/// @brief Svgリソース
	struct SvgResource
	{
		ComPtr<ID2D1SvgDocument> document{};  ///< SVGドキュメント
	};

	/// @brief シェーダ読み込み設定
	struct SvgLoadConfig
	{
		inline SvgLoadConfig(
		    const fs::path& _file) :
		    file{ _file }
		{
		}

		fs::path file{};

		HashValue GetHash() const
		{
			HashValue hashValue{};
			return hashValue;
		}
	};

	/// @brief シェーダリソースを格納
	class SvgRegistry : public ResourceRegistryBase<SvgResource, SvgLoadConfig>
	{
	  public:
		SvgRegistry()  = default;
		~SvgRegistry() = default;

		/// @brief 試しにシェーダをロードする
		/// @param _config 読み込み設定
		/// @param _out ロード出力先
		/// @return ロードに成功 true / false
		bool TryLoad(SvgLoadConfig&& _config, SvgResource& _out) override;

	  private:
	};

	/// @brief 型トレイツ: シェーダ
	template <> struct ResourceTraits<ResourceType::Svg>
	{
		using DataT       = SvgResource;
		using RegistryT   = SvgRegistry;
		using LoadConfigT = fs::path;
	};
}  // namespace cha
