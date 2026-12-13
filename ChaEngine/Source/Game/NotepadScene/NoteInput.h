#pragma once
#include <Game/Game.h>

/// @brief 入力処理のデータ
struct NoteInputData
{
	NoteInputData(const GameObject _objStatus) :
		objStatus{ _objStatus }
	{
	}

	GameObject objStatus{};
	bool isInsertMode{ false };
};

/// @brief 入力処理
struct NoteInput : ObjectBase<NoteInputData>
{
	using ObjectBase<NoteInputData>::ObjectBase;

	/// @brief 開始処理
	void Update() override;
};