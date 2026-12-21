#pragma once
#include "../../BasePch.h"

namespace cha
{
	/// @brief リソースの種類
	enum struct ResourceType : uint32_t
	{
		Shader,          ///< シェーダ
		Surface,         ///< 面
		Model,           ///< 3Dモデル
		ModelFbx,        ///< 3Dモデル Fbx特化
		Texture,         ///< テクスチャ
		TextureWritable, ///< 書き込み可能なテクスチャ
		Svg,             ///< SVG画像
		Audio,           ///< 音声
		Material,        ///< コンスタントバッファへ送る素材データ
		ShaderPro,       ///< 高自由度なシェーダ
		Font,            ///< フォントリソース
		Effect,          ///< エフェクト
	};
}  // namespace cha
