#include "IMESystem.h"
#include <Base/Manager/WinMessageManager.h>
#include <Base/Manager/WinWindowManager.h>

namespace
{
	const std::wstring EMPTY_TEXT;
}

void IMESystem::Start()
{
	input = std::make_shared<cha::IMEInput>(Get<WinMessageManager>());
}

void IMESystem::Update()
{
	// 入力の処理は WinMessageManager のハンドラ経由で行われるため、毎フレームの処理は不要
}

void IMESystem::BeginInput(POINT _compPos)
{
	if (!input) return;

	// ウィンドウ未表示の場合は nullptr
	const HWND hWnd = Get<WinWindowManager>().GetWndHandle();
	if (!hWnd) return;

	input->Begin(hWnd, _compPos);
}

void IMESystem::EndInput()
{
	if (input)
	{
		input->End();
	}
}

bool IMESystem::IsInputting()
{
	return input && input->IsActive();
}

const std::wstring& IMESystem::GetComposition()
{
	return input ? input->GetComposition() : EMPTY_TEXT;
}

const std::wstring& IMESystem::GetText()
{
	return input ? input->GetText() : EMPTY_TEXT;
}

void IMESystem::ClearText()
{
	if (input)
	{
		input->ClearText();
	}
}