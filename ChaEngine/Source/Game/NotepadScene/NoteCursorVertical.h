#pragma once
#include <Game/Game.h>

/// @brief 挿入位置に表示する縦棒のデータ
struct NoteCursorVerticalData
{
	Component<UITransform> transform{ Vec2{ 0, 0 }, Vec2{ 32, 32 } };  ///< 座標系
	Component<UIImage> image{};          ///< 画像

	float frashBlackOutTime{ 0.1f };  ///< 消える時間
	float freshTimeLeftMax{ 0.3f };           ///< 点滅する時間
	float freshTimeLeft{ freshTimeLeftMax };  ///< 点滅残り時間

	Color COLOR_SHOW{ Color::FromWebCode(0x8C0DCE) };
	Color COLOR_HIDE{ Color::FromWebCode(0xF5E9D8) };
};

/// @brief 挿入位置に表示する縦棒
struct NoteCursorVertical : ObjectBase<NoteCursorVerticalData>
{
	/// @brief カーソル位置をセット
	/// @param _begin カーソル開始
	/// @param _size カーソルサイズ
	void SetCursor(const Vec2 _begin, const Vec2 _size);

	/// @brief 更新処理
	void Update() override;
};
