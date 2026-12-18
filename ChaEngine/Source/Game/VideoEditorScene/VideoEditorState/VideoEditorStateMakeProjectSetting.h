#pragma once
#include "../VideoEditorStateBase.h"

/// @brief プロジェクト新規作成の設定
class VideoEditorStateMakeProjectSetting : public VideoEditorStateBase
{
	/// @brief GUIの更新処理
	void UpdateGUI() override;

private:
	std::string projectName{};
};
