#pragma once
#include "../VideoEditorStateBase.h"

class VideoEditorStateEditting : public VideoEditorStateBase
{
public:
	/// @brief 更新処理
	void UpdateGUI() override;
};
