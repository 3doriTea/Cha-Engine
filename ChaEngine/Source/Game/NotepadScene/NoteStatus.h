#pragma once
#include <Game/Game.h>

struct NoteStatusData
{
	uint32_t count{};  ///< 文字番号
	uint32_t line{};   ///< 行番号
	uint32_t index{};  ///< 総文字インデックス

	uint32_t scroll{};         ///< 表示用スクロール
	uint32_t selectedBegin{};  ///< 選択の開始
	uint32_t selectedCount{};  ///< 選択の文字数
};

struct NoteStatus : ObjectBase<NoteStatusData>
{
};
