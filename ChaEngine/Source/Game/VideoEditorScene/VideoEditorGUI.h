#pragma once
#include <Game/Game.h>

struct VideoEditorGUIData
{
	GameObject objVideoEditorState{};  ///< 編集状態
};

struct VideoEditorGUI : ObjectBase<VideoEditorGUIData>
{
	/// @brief 開始処理
	void Start();
	/// @brief 更新処理
	void Update();
};
