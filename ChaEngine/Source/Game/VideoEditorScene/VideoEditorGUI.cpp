#include "pch\pch.h"
#include "VideoEditorGUI.h"
#include "IVideoEditorState.h"

void VideoEditorGUI::Update()
{
	ImGui::ShowDemoWindow();

	ImGui::Begin("##VideoEditorGUI");

	Get<IVideoEditorState>(objVideoEditorState).UpdateGUI();

	ImGui::End();
}
