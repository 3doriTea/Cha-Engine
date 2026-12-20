#include "VideoEditorThemeBrightGreen.h"

void VideoEditorThemeBrightGreen::Apply()
{
	ImGuiStyle& style = ImGui::GetStyle();
	ImVec4* colors = style.Colors;

	// ベース（暗すぎないグレーで映像のコントラストを邪魔しない）
	colors[ImGuiCol_WindowBg] = ImVec4(0.11f, 0.13f, 0.12f, 1.00f);
	colors[ImGuiCol_ChildBg] = ImVec4(0.09f, 0.11f, 0.10f, 1.00f);
	colors[ImGuiCol_PopupBg] = ImVec4(0.13f, 0.16f, 0.14f, 0.98f);
	colors[ImGuiCol_MenuBarBg] = ImVec4(0.14f, 0.17f, 0.15f, 1.00f);
	colors[ImGuiCol_Border] = ImVec4(0.24f, 0.31f, 0.27f, 0.65f);

	// テキスト
	colors[ImGuiCol_Text] = ImVec4(0.93f, 0.97f, 0.94f, 1.00f);
	colors[ImGuiCol_TextDisabled] = ImVec4(0.48f, 0.56f, 0.51f, 1.00f);

	// 入力欄・フレーム（タイムラインのトラック背景やスライダー下地にも効く）
	colors[ImGuiCol_FrameBg] = ImVec4(0.17f, 0.22f, 0.19f, 1.00f);
	colors[ImGuiCol_FrameBgHovered] = ImVec4(0.22f, 0.33f, 0.26f, 1.00f);
	colors[ImGuiCol_FrameBgActive] = ImVec4(0.26f, 0.44f, 0.32f, 1.00f);

	// アクセント（明るい緑：再生ボタン・選択クリップ・チェック・スライダーつまみ）
	const ImVec4 mintBright = ImVec4(0.24f, 0.84f, 0.48f, 1.00f);
	const ImVec4 mintHover = ImVec4(0.36f, 0.92f, 0.58f, 1.00f);
	const ImVec4 mintActive = ImVec4(0.16f, 0.70f, 0.39f, 1.00f);

	colors[ImGuiCol_Button] = ImVec4(0.18f, 0.36f, 0.25f, 1.00f);
	colors[ImGuiCol_ButtonHovered] = ImVec4(0.24f, 0.56f, 0.36f, 1.00f);
	colors[ImGuiCol_ButtonActive] = mintBright;

	colors[ImGuiCol_CheckMark] = mintBright;
	colors[ImGuiCol_SliderGrab] = mintBright;
	colors[ImGuiCol_SliderGrabActive] = mintHover;

	// ヘッダ・選択行（プロジェクト一覧やエフェクトツリー）
	colors[ImGuiCol_Header] = ImVec4(0.20f, 0.42f, 0.29f, 0.75f);
	colors[ImGuiCol_HeaderHovered] = ImVec4(0.26f, 0.60f, 0.39f, 0.85f);
	colors[ImGuiCol_HeaderActive] = mintActive;

	// タブ・ドッキング（アクティブタブを明るい緑のライン/面で主張）
	colors[ImGuiCol_Tab] = ImVec4(0.14f, 0.20f, 0.16f, 1.00f);
	colors[ImGuiCol_TabHovered] = ImVec4(0.24f, 0.55f, 0.36f, 1.00f);
	colors[ImGuiCol_TabSelected] = ImVec4(0.20f, 0.48f, 0.31f, 1.00f); // バージョンにより TabActive
	colors[ImGuiCol_DockingPreview] = ImVec4(0.24f, 0.84f, 0.48f, 0.45f);

	// セパレータ・リサイズグリップ（画面分割の境界線）
	colors[ImGuiCol_Separator] = ImVec4(0.22f, 0.30f, 0.25f, 1.00f);
	colors[ImGuiCol_SeparatorHovered] = mintBright;
	colors[ImGuiCol_SeparatorActive] = mintHover;
	colors[ImGuiCol_ResizeGrip] = ImVec4(0.24f, 0.84f, 0.48f, 0.25f);
	colors[ImGuiCol_ResizeGripHovered] = mintHover;
	colors[ImGuiCol_ResizeGripActive] = mintBright;

	// 動画編集らしい少し引き締まった角丸・余白
	style.WindowRounding = 4.0f;
	style.ChildRounding = 4.0f;
	style.FrameRounding = 3.0f;
	style.PopupRounding = 4.0f;
	style.GrabRounding = 3.0f;
	style.TabRounding = 3.0f;
	style.ScrollbarRounding = 6.0f;
	style.WindowBorderSize = 1.0f;
	style.FrameBorderSize = 1.0f;
}
