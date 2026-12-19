#pragma once
#include <Base/Base.h>

/// @brief 海の波源マテリアル
struct SeaMaterialProperty_
{
	Float4 PosX_PosY_PosZ{};
	Float4 Velocity_Radius{};
};

/// @brief 海の波源マテリアル
using SeaMaterialProperty = MaterialProperty<SeaMaterialProperty_>;
