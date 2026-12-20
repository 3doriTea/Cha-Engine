#include "pch\pch.h"
#include "VideoEditorStateHome.h"
#include "VideoEditorStateMakeProjectSetting.h"
//#include "VideoE"

void VideoEditorStateHome::StartGUI()
{
}

void VideoEditorStateHome::UpdateGUI()
{
	if (ImGui::Button("新規プロジェクト"))
	{
		Change<VideoEditorStateMakeProjectSetting>();
	}
	if (ImGui::Button("プロジェクトを開く"))
	{

	}
}
