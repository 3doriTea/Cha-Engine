#pragma once
#include <Game/Game.h>

struct NoteCursorData
{
	Component<UITransform> transform{ Vec2{ 0, 0 }, Vec2{ 32, 32 } };  ///< 座標系
	Component<UIImage> image{};          ///< 画像

	float frashBlackOutTime{ 0.1f };  ///< 消える時間
	float freshTimeLeftMax{ 0.3f };           ///< 点滅する時間
	float freshTimeLeft{ freshTimeLeftMax };  ///< 点滅残り時間

	Color COLOR_SHOW{ Color::FromWebCode(0x2FA4D7) };
	Color COLOR_HIDE{ Color::FromWebCode(0xF5E9D8) };
};

struct NoteCursor : ObjectBase<NoteCursorData>
{
	/// @brief レイアウト更新
	/// @param _metrics レイアウト
	void UpdateNote(const TextMetricsResult& _metrics);
	/// @brief 開始処理
	void Start() override;
	/// @brief 更新処理
	void Update() override;
};
