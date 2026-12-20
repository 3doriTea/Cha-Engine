#pragma once
#include "../IVideoEditorTheme.h"

/// @brief テーマカラー：明るい緑色
class VideoEditorThemeBrightGreen : public IVideoEditorTheme
{
public:
	/// @brief コンストラクタ
	VideoEditorThemeBrightGreen() = default;
	/// @brief デストラクタ
	virtual ~VideoEditorThemeBrightGreen() = default;

	/// @brief 適用する
	void Apply() override;
};
