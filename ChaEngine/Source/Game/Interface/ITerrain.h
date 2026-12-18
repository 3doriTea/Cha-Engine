#pragma once
#include <Game/Game.h>

/// @brief 地形インタフェース
class ITerrain
{
  public:
	/// @brief コンストラクタ
	ITerrain() = default;
	/// @brief デストラクタ
	virtual ~ITerrain() = default;

	/// @brief ある点の高さを取得する
	/// @param _positionX 座標X
	/// @param _positionZ 座標Z
	/// @return 地形の高さ
	virtual float GetHeight(const float _positionX, const float _positionZ) = 0;

	/// @brief ある点の法線を取得する
	/// @param _positionX 座標X
	/// @param _positionZ 座標Z
	/// @return 地形の法線ベクトル
	virtual Vec3 GetNormal(const float _positionX, const float _positionZ) = 0;

	/// @brief 地形のサイズを取得する
	/// @return 地形のサイズ
	virtual Vec3 GetSize() = 0;

	/// @brief 最小地点のワールド座標を取得する
	/// @return 最小地点のワールド座標
	virtual Vec3 GetMinPosition() = 0;

	/// @brief 最大地点のワールド座標を取得する
	/// @return 最大地点のワールド座標
	virtual Vec3 GetMaxPosition() = 0;
};
