#pragma once
#include <Base/Base.h>

/// @brief 海のカメラ描画用マテリアル
struct SeaCameraMaterialProperty_
{
	Mat4x4 SeaCamera_InvViewProjection;
	Float4 SeaCamera_SeaLevel_MaxDistance_PadX_PadY;    // 海面の基準 Y, 投影上限距離
};

/// @brief 海のカメラ描画用マテリアル
using SeaCameraMaterialProperty = MaterialProperty<SeaCameraMaterialProperty_>;
