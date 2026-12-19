#pragma once
#include "../../../BasePch.h"
#include "../Material/MaterialProperty.h"

namespace cha
{
	/// @brief モデルマテリアルのプロパティ
	struct ModelMaterialProperty_
	{
		Mat4x4 toWorldMatrix{ Mat4x4::Identity() };  ///< ワールド行列
		Int4 hasTextureSkinAnim{};                   ///< テクスチャがあるか, スキンアニメーションするか
		Float4 baseColor{};                          ///< ベースとなるカラー
		Float4 addColor{};                           ///< 加算カラー
	};

	/// @brief モデルマテリアルのプロパティ
	using ModelMaterialProperty = MaterialProperty<ModelMaterialProperty_>;
}  // namespace cha
