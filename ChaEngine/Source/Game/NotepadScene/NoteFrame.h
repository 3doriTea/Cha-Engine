#pragma once
#include <Game/Game.h>

struct NoteFrameData
{
	Component<UITransform> transform{ Vec2{ 0, 0 }, Vec2{ 600, 300 } };
	Component<UIImage> image{};

	GameObject objNoteStatus{};  ///< ノートのステータス
	GameObject objNoteCursor{};  ///< ノートのカーソル
	GameObject objNoteText{};    ///< ノートで扱うテキスト
	GameObject objNoteInput{};   ///< ノートで入力
};

struct NoteFrame : ObjectBase<NoteFrameData>
{
	void Start() override;
	void Update() override;
};
