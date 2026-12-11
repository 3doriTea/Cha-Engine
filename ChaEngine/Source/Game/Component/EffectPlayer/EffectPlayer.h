#pragma once
#include <Game/System/EffectSystem.h>
/// @brief エフェクト再生コンポーネント
struct EffectPlayer : ComponentBase<EffectPlayer>
{
	/// @brief デフォルトのコンストラクタ
	EffectPlayer() = default;
	// ループするか
	bool isLoop{ false };
	// 破棄するか
	bool destroyMe{ false };
	// エフェクトの再生速度
	float playSpeed{ 1.0f };
	/// @brief エフェクトをリセットする。エフェクトの参照、ハンドル、経過時間をリセット
	void Reset();
	Effekseer::Handle handle{};           ///< エフェクトのハンドル
	Effekseer::EffectRef ref{ nullptr };  ///< エフェクトの参照
	double elapsedTime{ 0.0 };            ///< 経過時間
};