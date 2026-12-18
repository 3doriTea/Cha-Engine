#pragma once
#include <Game/Game.h>
#include <Game/Interface/ITerrain.h>

/// @brief 地面システムのデータ
struct GroundSystemData
{
	ITerrain* pMainTerrain{ nullptr };  ///< 地形
};

/// @brief 地面システム
struct GroundSystem : SystemObjectBase<GroundSystem, GroundSystemData>, ITerrain
{
	/// @brief 地形をセットする
	/// @param _pTerrain
	void SetMainTrrain(
	    ITerrain* _pTerrain)
	{
		pMainTerrain = _pTerrain;
	}

	/// @brief ある点の高さを取得する
	/// @param _positionX 座標X
	/// @param _positionZ 座標Z
	/// @return 地形の高さ
	float GetHeight(
	    const float _positionX,
	    const float _positionZ) override
	{
		if (pMainTerrain)
		{
			return pMainTerrain->GetHeight(_positionX, _positionZ);
		}
		return 0.0f;
	}

	/// @brief ある点の法線を取得する
	/// @param _positionX 座標X
	/// @param _positionZ 座標Z
	/// @return 地形の法線ベクトル
	Vec3 GetNormal(
	    const float _positionX,
	    const float _positionZ) override
	{
		if (pMainTerrain)
		{
			return pMainTerrain->GetNormal(_positionX, _positionZ);
		}
		return Vec3::Up();
	}

	/// @brief 地形のサイズを取得する
	/// @return 地形のサイズ
	Vec3 GetSize() override
	{
		if (pMainTerrain)
		{
			return pMainTerrain->GetSize();
		}
		return Vec3::Zero();
	}

	/// @brief 最小地点のワールド座標を取得する
	/// @return 最小地点のワールド座標
	Vec3 GetMinPosition()
	{
		if (pMainTerrain)
		{
			return pMainTerrain->GetMinPosition();
		}
		return Vec3::Zero();
	}

	/// @brief 最大地点のワールド座標を取得する
	/// @return 最大地点のワールド座標
	Vec3 GetMaxPosition()
	{
		if (pMainTerrain)
		{
			return pMainTerrain->GetMaxPosition();
		}
		return Vec3::Zero();
	}
};
