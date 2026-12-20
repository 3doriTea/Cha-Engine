#include "pch\pch.h"
#include "VideoEditorStateMakeProjectSetting.h"
#include "VideoEditorStateEditting.h"

void VideoEditorStateMakeProjectSetting::StartGUI()
{
}

void VideoEditorStateMakeProjectSetting::UpdateGUI()
{
	ImGui::Text("新規プロジェクト");
	ImGui::InputText("プロジェクト名", &projectName);
	if (ImGui::Button("作成"))
	{
		Change<VideoEditorStateEditting>(projectName);
	}
}
