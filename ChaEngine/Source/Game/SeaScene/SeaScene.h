#pragma once
#include <Game/Game.h>

/// @brief 海のシーン
struct SeaScene : SceneBase
{
	/// @brief 開始処理
	void Start() override;

	GameObject objSea{};  ///< 海オブジェクト
};
