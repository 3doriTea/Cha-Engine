#pragma once
#include "../VideoEditorStateBase.h"

class VideoEditorStateEditting : public VideoEditorStateBase
{
public:
	VIDEOEDITORSTATEBASE_HEAD

	/// @brief 更新処理
	void UpdateGUI() override;
};
