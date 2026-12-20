#pragma once
#include <Game/Game.h>

/// @brief ビデオエディタの状態
class IVideoEditorState
{
public:
	/// @brief コンストラクタ
	IVideoEditorState() = default;
	/// @brief デストラクタ
	virtual ~IVideoEditorState() = default;

	/// @brief メインパネルを隠すか
	/// @return 隠す true / false
	virtual bool IsHideMainPanel() const = 0;

	/// @brief 更新処理
	virtual void UpdateGUI() = 0;
};
