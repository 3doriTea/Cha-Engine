#pragma once
#include <Game/Game.h>
#include <Game/Common/SurfacePlane.h>

struct SeaData
{
	float hegiht{};  ///< 水面の高さ

	Resource<Shader> shaderMain{ "Shader/Sea.hlsl" };  ///< シェーダ
	
	//地面テクスチャ変更場所
	//Resource<Texture> texture{ "Texture/Water/.png", true };
	Resource<Texture> textureNormal{ "Texture/Water/water_normal.png", true };

	Resource<Texture> textureWaveInput{ "Texture/Empty256.png"};     ///< 入力
	Resource<Texture> textureWavePrev{ "Texture/Empty256.png" };      ///< 1つ前
	Resource<Texture> textureWavePrevPrev{ "Texture/Empty256.png" };  ///< 2つ前

	Resource<Material> material{};
	Resource<Surface> surface{};  ///< 面

	SurfacePlane surfacePlane{ surface };  ///< 面

	bool swaped{ true };
};

/// @brief 海
struct Sea : ObjectBase<SeaData>
{
	/// @brief 開始処理
	void Start() override;
	void Draw() override;
};
