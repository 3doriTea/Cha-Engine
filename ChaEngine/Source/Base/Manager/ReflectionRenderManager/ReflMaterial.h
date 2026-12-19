#pragma once
#include <Base/Base.h>

/// @brief 反射描画用のカメラのマテリアル
struct ReflMaterialProperty_
{
	Float4 ReflMaterial_IsRender_Level;
};

/// @brief 反射描画用のカメラのマテリアル
using ReflMaterialProperty = MaterialProperty<ReflMaterialProperty_>;
