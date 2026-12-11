#pragma once
#include <Base/Base.h>
#include "../Component/Transform.h"

/// @brief カメラの投影モード
enum struct CameraSystemProjectionMode
{
	Orthographic,  // 並行投影
	Perspective,   // 透視投影
};

/// @brief カメラ本体のシステムデータ
struct CameraSystemData
{
	Component<Transform> transform{};               ///< 座標系
	Mat4x4 viewMatrix{ Mat4x4::Identity() };        ///< ビュー行列
	Mat4x4 projectionMatrix{ Mat4x4::Identity() };  ///< プロジェクト行列
	float nearClipDistance{ 0.1f };                 ///< 最も近い描画距離
	float farClipDistance{ 1000.0f };               ///< 最も遠い描画距離

	float fieldOfViewRad{ DirectX::XM_PIDIV4 };  ///< FOVのラジアン
	Vec2 orthographicSize{ 500, 500 };           ///< 並行投影の場合のサイズ

	CameraSystemProjectionMode projectionMode{ CameraSystemProjectionMode::Perspective };  ///< 現在の投影モード

	Resource<ResourceType::Material> cameraMaterial{};  ///< シェーダへ送信用のカメラマテリアル
};

/// @brief カメラ本体のシステム
struct CameraSystem : SystemObjectBase<CameraSystem, CameraSystemData>
{
	/// @brief 開始処理
	void Start() override;
	/// @brief 更新処理
	void Update() override;

	/// @brief 投影モードを設定する
	/// @param _mode 設定する投影モード
	inline void SetProjectionMode(
	    CameraSystemProjectionMode _mode)
	{
		projectionMode = _mode;
	}
};
