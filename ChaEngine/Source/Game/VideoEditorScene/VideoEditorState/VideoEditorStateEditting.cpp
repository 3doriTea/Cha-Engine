#include "pch\pch.h"
#include "VideoEditorStateEditting.h"
#include <Base/Manager/IssueManager.h>
#include <Base/Manager/UIManager.h>

void VideoEditorStateEditting::StartGUI(const std::string& _projectName)
{
	projectName_ = _projectName;
}

void VideoEditorStateEditting::UpdateGUI()
{
	if (ImGui::BeginMainMenuBar())
	{
		if (ImGui::BeginMenu("ファイル"))
		{
			if (ImGui::MenuItem("新規プロジェクト", "Ctrl+N"))
			{
				// 新規処理
			}
			if (ImGui::MenuItem("プロジェクトを開く", "Ctrl+O"))
			{
				// 開く処理
			}
			if (ImGui::MenuItem("プロジェクトを保存", "Ctrl+S"))
			{
				// 保存処理
			}

			ImGui::Separator();

			if (ImGui::BeginMenu("最近使ったプロジェクト"))
			{
				if (ImGui::MenuItem("ProjectA.proj")) { /* ... */ }
				if (ImGui::MenuItem("ProjectB.proj")) { /* ... */ }
				ImGui::EndMenu();
			}

			ImGui::Separator();

			if (ImGui::MenuItem("終了", "Alt+F4"))
			{
				// 終了フラグを立てる
				Get<IssueManager>().Error(L"ゲーム終了");
			}

			ImGui::EndMenu();
		}

		ImGui::EndMainMenuBar();
	}
	ImGui::SliderInt4("テスト", values_.data(), -10, 10);
}

void VideoEditorStateEditting::Draw()
{
	Get<UIManager>().AddRenderer([this]
	{
		Get<D2DManager>().DrawVector(preview, Vec2{ 0, 0 }, Vec2{ 1, 1 });
	}, UILayerOrder{}, true);
}
