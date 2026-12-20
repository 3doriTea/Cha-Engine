#pragma once
#include "../VideoEditorStateBase.h"

class VideoEditorStateEditting : public VideoEditorStateBase
{
public:
	VIDEOEDITORSTATEBASE_HEAD;

	/// @brief メインパネルを隠す
	bool IsHideMainPanel() const override { return true; }

	/// @brief 開始処理
	/// @param _projectName プロジェクト名
	void StartGUI(const std::string& _projectName);

	/// @brief 更新処理
	void UpdateGUI() override;

private:
	std::string projectName_{};

	std::array<int32_t, 4> values_{};
};
