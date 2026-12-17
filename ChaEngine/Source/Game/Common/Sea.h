#pragma once
#include <Game/Game.h>
#include <Game/Common/SurfacePlane.h>

struct SeaData
{
	float hegiht{};  ///< 水面の高さ

	Resource<Shader> shaderMain{ "Shader/Sea.hlsl" };  ///< シェーダ
	
	//地面テクスチャ変更場所
	Resource<Texture> texture{ "Texture/Water/.png", true };
	Resource<Texture> textureNormal{ "Texture/Water/water_normal.png", true };

	Resource<Material> material{};
	Resource<Surface> surface{};  ///< 面

	SurfacePlane surfacePlane{ surface };  ///< 面
};

/// @brief 海
struct Sea : ObjectBase<SeaData>
{
	/// @brief 開始処理
	void Start() override;
};
