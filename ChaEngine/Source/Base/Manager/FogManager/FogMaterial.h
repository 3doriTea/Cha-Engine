#pragma once
#include <Base/Base.h>

/// @brief 霧のマテリアルプロパティ
struct FogMaterialProperty_
{
	Float4 FogMaterial_FogBegin_FogEnd{};  ///< 霧の開始距離、終了距離
	Color FogMaterial_FogColor{};          ///< 霧の色
};

/// @brief 霧のマテリアルプロパティ
using FogMaterialProperty = MaterialProperty<FogMaterialProperty_>;
