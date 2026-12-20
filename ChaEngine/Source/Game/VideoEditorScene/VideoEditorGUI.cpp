#include "pch\pch.h"
#include "VideoEditorGUI.h"
#include "IVideoEditorState.h"
#include "VideoEditorState/VideoEditorStateHome.h"
#include "IVideoEditorTheme.h"
#include "VideoEditorTheme/VideoEditorThemeBrightGreen.h"

void VideoEditorGUI::Start()
{
	objVideoEditorState = GetScene().Instantiate< VideoEditorStateHome>(this->ToGameObject());

	VideoEditorThemeBrightGreen theme{};
	theme.Apply();
}

void VideoEditorGUI::Update()
{
	ImGui::ShowDemoWindow();


	if (!objVideoEditorState.IsEmpty())
	{
		IVideoEditorState& state = Get<IVideoEditorState>(objVideoEditorState);
		if (!state.IsHideMainPanel())
		{
			ImGui::Begin("##VideoEditorGUI");
		}
		state.UpdateGUI();
		if (!state.IsHideMainPanel())
		{
			ImGui::End();
		}
	}

}
