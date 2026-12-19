#pragma once
#include <Base/Base.h>

/// @brief 海の波源マテリアル
struct SeaMaterialProperty_
{
	Float4 PosX_PosY_PosZ{};
	Float4 Velocity_Radius{};
	Float4 SeaMaterial_SimSizeX_SimSizeY{};
	Float4 SeaMaterial_MeshWorldSizeX_MeshWorldSizeY_MeshWorldSizeZ_MeshResolution{};
};

/// @brief 海の波源マテリアル
using SeaMaterialProperty = MaterialProperty<SeaMaterialProperty_>;
