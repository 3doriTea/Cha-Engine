#pragma once
#include <Game/Game.h>

struct NoteFrameData
{
	Component<UITransform> transform{ Vec2{ 0, 0 }, Vec2{ 600, 300 } };
	Component<UIImage> image{};

	GameObject objNoteCursor{};  ///< ノートのカーソル
	GameObject objNoteText{};    ///< ノートで扱うテキスト
};

struct NoteFrame : ObjectBase<NoteFrameData>
{
	void Start() override;
	void Update() override;
};
