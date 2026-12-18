#pragma once
#include <Game/Game.h>
#include "../VideoEditorStateBase.h"

class VideoEditorStateHome : public VideoEditorStateBase
{
public:
	VIDEOEDITORSTATEBASE_HEAD

	/// @brief 更新処理
	void UpdateGUI() override;
};
