#include "pch\pch.h"
#include "VideoEditorStateMakeProjectSetting.h"

void VideoEditorStateMakeProjectSetting::UpdateGUI()
{
	ImGui::Text("新規プロジェクト");
	ImGui::InputText("プロジェクト名", &projectName);
}
