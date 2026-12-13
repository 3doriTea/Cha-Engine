#pragma once
#include <Game/Game.h>

/// @brief クリップボードシステム
struct ClipboardSystem : SystemObjectBase<ClipboardSystem>
{
	/// @brief クリップボードに文字列をコピーする
	/// @param _content UTF8文字列
	/// @return コピー成功
	bool SetClipboardUTF8(const std::string_view _content);
	/// @brief クリップボードから文字列を取得する
	/// @return UTF8文字列
	std::string GetClipboardUTF8();
};
