#pragma once
#include "../VideoEditorStateBase.h"

/// @brief プロジェクト新規作成の設定
class VideoEditorStateMakeProjectSetting : public VideoEditorStateBase
{
public:
	VIDEOEDITORSTATEBASE_HEAD;

	void StartGUI();

	/// @brief GUIの更新処理
	void UpdateGUI() override;

private:
	std::string projectName{};
};
