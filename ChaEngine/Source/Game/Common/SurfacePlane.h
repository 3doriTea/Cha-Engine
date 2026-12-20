#pragma once
#include <Game/Game.h>

using HeightMap = std::vector<std::vector<uint16_t>>;

/// @brief 板サーフェイス
class SurfacePlane
{
public:
	SurfacePlane(Resource<Surface>& surface);
	~SurfacePlane() = default;

	/// @brief 高さを設定する
	/// @param _position 座標
	/// @param _height 高さ
	void SetHeight(const Vec2Int _position, const float _height);

	/// @brief 高さを設定する
	void SetHeight(const float _height);

	/// @brief 高さを取得する
	/// @param _position 座標
	/// @return 高さ
	float GetHeight(const Vec2Int _position);

	/// @brief 面を再生成する
	void Regenerate();

	/// @brief 面の大きさ
	/// @param _scale 
	void SetScale(const Vec3 _scale) { scale_ = _scale; }

	/// @brief 面の解像度(1ペン)を設定する
	/// @param _resolution 
	void SetResolution(const uint32_t _resolution) { resolution_ = _resolution; }

private:
	Vec3 scale_{ 1, 1, 1 };       ///< 面のワールド座標での大きさ
	float offsetHeight{};         ///< オフセット
	uint32_t resolution_{ 32 };   ///< 面1辺の頂点数
	HeightMap heightMap_{};       ///< 高さマップ
	Resource<Surface>& surface_;  ///< 面
};
