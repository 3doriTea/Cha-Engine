#pragma once
#include <Game/Game.h>

/// @brief ソフトのテーマカラーインタフェース
class IVideoEditorTheme
{
public:
	/// @brief コンストラクタ
	IVideoEditorTheme() = default;
	/// @brief デストラクタ
	virtual ~IVideoEditorTheme() = default;

	/// @brief 適用する
	virtual void Apply() = 0;
};
