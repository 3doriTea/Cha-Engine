#pragma once
#include <Game/Game.h>

/// @brief デバッグ用カメラのデータ
struct DebugCameraData
{
	Vec2 angles{ 0.555f, -5.556f };            ///< 現在のカメラの角度
	Vec3 position{ -15.301f, 33.853f, -19.933f };  ///< 現在のカメラの座標
	float moveSpeedPerSec{ 0.01f };            ///< カメラの移動スピード(/秒)
	float rotateSpeedPerSec{ 1.0f };           ///< カメラの回転スピード(/秒)
	GameObject objDebugPoint{};                ///< デバッグポイントのオブジェクト

	bool isEnabled{ false };  ///< 操作が有効である true / false
};

/// @brief デバッグ用カメラ
struct DebugCamera : ObjectBase<DebugCameraData>
{
	/// @brief 開始処理
	void Start() override;
	/// @brief 更新処理
	void Update() override;
};
