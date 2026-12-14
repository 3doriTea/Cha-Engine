#include "pch\pch.h"
#include "NoteInput.h"
#include "NoteStatus.h"
#include <Game/System/IMESystem.h>
#include <Game/System/ClipboardSystem.h>
#include <gemilib/UTF8.h>

void NoteInput::Update()
{
	NoteStatus& status = Get<NoteStatus>(objStatus);
	InputSystem& inputSystem = Get<InputSystem>();
	IMESystem& imeSystem = Get<IMESystem>();

	const bool pressedShift = inputSystem.GetKey(KeyCode::LeftShift) || inputSystem.GetKey(KeyCode::RightShift);
	status.SetSelectExtend(pressedShift);

	if (inputSystem.GetKeyDown(KeyCode::Left) || (!isInsertMode && inputSystem.GetKeyDown(KeyCode::H)))
	{
		status.MoveLeft();
	}
	if (inputSystem.GetKeyDown(KeyCode::Right) || (!isInsertMode && inputSystem.GetKeyDown(KeyCode::L)))
	{
		status.MoveRight();
	}
	if (inputSystem.GetKeyDown(KeyCode::Up) || (!isInsertMode && inputSystem.GetKeyDown(KeyCode::K)))
	{
		status.MoveUp();
	}
	if (inputSystem.GetKeyDown(KeyCode::Down) || (!isInsertMode && inputSystem.GetKeyDown(KeyCode::J)))
	{
		status.MoveDown();
	}
	if (imeSystem.GetText().size() > 0)
	{
		status.InsertTextAtCursor(gemilib::WideToUTF8(imeSystem.GetText()));
		imeSystem.ClearText();
	}
	else if (isInsertMode && inputSystem.GetKeyDown(KeyCode::Enter))
	{
		status.InsertNewLineAtCursor();
	}
	if (inputSystem.GetKeyDown(KeyCode::Back))
	{
		status.Backspace();
	}
	if (inputSystem.GetKeyDown(KeyCode::Delete))
	{
		status.DeleteForward();
	}

	if (!isInsertMode && inputSystem.GetKeyDown(KeyCode::I))
	{
		isInsertMode = true;
		imeSystem.BeginInput();
	}
	if (isInsertMode && inputSystem.GetKeyDown(KeyCode::Escape))
	{
		isInsertMode = false;
		imeSystem.EndInput();
	}
	
	// コントロールを押しているときの処理
	const bool pressedCtrl = inputSystem.GetKey(KeyCode::LeftControl) || inputSystem.GetKey(KeyCode::RightControl);
	if (pressedCtrl)
	{
		if (inputSystem.GetKeyDown(KeyCode::C))
		{
			std::string_view selected = status.GetSelectedText();
			if (selected.empty())
			{
				status.SelectCurrentLine();
				selected = status.GetSelectedText();
				status.ClearSelection();
			}
			if (!selected.empty())
			{
				Get<ClipboardSystem>().SetClipboardUTF8(selected);
			}
		}
		if (inputSystem.GetKeyDown(KeyCode::X))
		{
			std::string_view selected = status.GetSelectedText();
			if (selected.empty())
			{
				status.SelectCurrentLine();
				selected = status.GetSelectedText();
			}
			if (!selected.empty())
			{
				status.Backspace();
				Get<ClipboardSystem>().SetClipboardUTF8(selected);
			}
			status.ClearSelection();
		}
		if (inputSystem.GetKeyDown(KeyCode::V))
		{
			const std::string pasted = Get<ClipboardSystem>().GetClipboardUTF8();
			if (!pasted.empty())
			{
				status.InsertTextAtCursor(pasted);
			}
		}
		if (inputSystem.GetKeyDown(KeyCode::Home))
		{
			status.MoveDocumentStart();
		}
		if (inputSystem.GetKeyDown(KeyCode::End))
		{
			status.MoveDocumentEnd();
		}
		if (inputSystem.GetKeyDown(KeyCode::A))
		{
			status.SelectAll();
		}
	}
	else
	{
		if (inputSystem.GetKeyDown(KeyCode::Home))
		{
			status.MoveLineHome();
		}
		if (inputSystem.GetKeyDown(KeyCode::End))
		{
			status.MoveLineEnd();
		}
	}

	ImGui::Begin("NoteInput");

	ImGui::Text("Composition:%s", gemilib::WideToUTF8(imeSystem.GetComposition()).c_str());
	ImGui::Text("Text:%s", gemilib::WideToUTF8(imeSystem.GetText()).c_str());

	ImGui::End();
}