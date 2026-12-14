#pragma once
#include <Game/Game.h>
#include "NoteStatusChangedCallback.h"

struct NoteFrameData
{
	Component<UITransform> transform{ Vec2{ 0, 0 }, Vec2{ 900, 700 } };
	Component<UIImage> image{};

	GameObject objNoteStatus{};  ///< ノートのステータス
	GameObject objNoteCursorBegin{};  ///< ノートのカーソル
	GameObject objNoteCursorMid{};  ///< ノートのカーソル
	GameObject objNoteCursorEnd{};  ///< ノートのカーソル
	GameObject objNoteCursorVertical{};  ///< ノートのカーソル
	GameObject objNoteText{};    ///< ノートで扱うテキスト
	GameObject objNoteInput{};   ///< ノートで入力

	CallbackId changedCallbackId{};  ///< 変更時のコールバックId
	CallbackId cursorChangedCallbackId{};  ///< カーソル変更時のコールバックId
};

struct NoteFrame : ObjectBase<NoteFrameData>
{
	void Start() override;
	void Update() override;

	/// @brief 指定した総文字インデックスの文字領域（始点・終点）を取得する
	/// @param index 総文字インデックス
	/// @return { 始点(左上), 終点(右下) }
	std::pair<Vec2, Vec2> GetRect(const uint32_t index);
};
