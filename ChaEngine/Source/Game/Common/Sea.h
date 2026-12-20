#pragma once
#include <Game/Game.h>
#include <Game/Common/SurfacePlane.h>

struct SeaData
{
	/// @brief 波源の情報
	struct WaveSource
	{
		Vec3 position{};
		float radius{ 1.0f };
		float velocity{ 1.0f };
	};

	float height{ -10.0f };  ///< 水面の高さ

	Resource<Shader> shaderMain{ "Shader/SeaCamera.hlsl", RasterizerConfig{ .cullMode = D3D11_CULL_NONE, .fillMode = D3D11_FILL_SOLID, } };  ///< シェーダ
	//Resource<Shader> shaderMain{ "Shader/Sea.hlsl", RasterizerConfig{ .cullMode = D3D11_CULL_NONE, .fillMode = D3D11_FILL_SOLID, } };  ///< シェーダ
	Resource<Shader> shaderCopy{ "Shader/SeaCopy.hlsl", RasterizerConfig{ .cullMode = D3D11_CULL_NONE } };  ///< シェーダ
	Resource<Shader> shaderWave{ "Shader/SeaWave.hlsl", RasterizerConfig{ .cullMode = D3D11_CULL_NONE } };  ///< シェーダ
	Resource<Shader> shaderInput{ "Shader/SeaInput.hlsl", RasterizerConfig{ .cullMode = D3D11_CULL_NONE } };  ///< シェーダ
	
	//地面テクスチャ変更場所
	//Resource<Texture> texture{ "Texture/Water/.png", true };
	Resource<Texture> textureNormal{ "Texture/Water/water_normal.png", true };

	Resource<TextureWritable> textureWaveInput   { TextureWritableLoadConfig{ Vec2Int{ 1024, 1024 }, DEFAULT_SAMPER_DESC_WRITABLE, TextureWritableType_Standard, DXGI_FORMAT_R16G16B16A16_FLOAT} };     ///< 入力
	Resource<TextureWritable> textureWavePrev    { TextureWritableLoadConfig{ Vec2Int{ 1024, 1024 }, DEFAULT_SAMPER_DESC_WRITABLE, TextureWritableType_Standard, DXGI_FORMAT_R16G16B16A16_FLOAT } };      ///< 1つ前
	Resource<TextureWritable> textureWavePrevPrev{ TextureWritableLoadConfig{ Vec2Int{ 1024, 1024 }, DEFAULT_SAMPER_DESC_WRITABLE, TextureWritableType_Standard, DXGI_FORMAT_R16G16B16A16_FLOAT } };  ///< 2つ前
	Resource<TextureWritable> textureWaveOut     { TextureWritableLoadConfig{ Vec2Int{ 1024, 1024 }, DEFAULT_SAMPER_DESC_WRITABLE, TextureWritableType_Standard, DXGI_FORMAT_R16G16B16A16_FLOAT } };       ///< 出力

	Resource<Material> materialSource{};  ///< 波源マテリアル
	Resource<Material> materialCamera{};  ///< 波カメラマテリアル
	Resource<Surface> surface{};  ///< 面

	uint32_t resolution{ 1024 };
	Vec3 planeScale{ 100, 10, 100 };

	SurfacePlane surfacePlane{ surface };  ///< 面

	bool swaped{ true };

	std::vector<WaveSource> waveSourceQueue{};  ///< 波源キュー
};

/// @brief 海
struct Sea : ObjectBase<SeaData>
{
	/// @brief 開始処理
	void Start() override;
	/// @brief 更新処理
	void Update() override;
	/// @brief 描画処理
	void Draw() override;

	/// @brief 波源を追加
	/// @param _waveSource 波源情報
	void AddWaveSource(WaveSource&& _waveSource)
	{
		waveSourceQueue.emplace_back(std::move(_waveSource));
	}
};
