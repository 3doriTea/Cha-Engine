#include "pch\pch.h"
#include "NoteInput.h"
#include "NoteStatus.h"
#include <Game/System/IMESystem.h>
#include <Game/System/ClipboardSystem.h>
#include <gemilib/UTF8.h>
#include <gemilib/Dialog.h>


void NoteInput::Update()
{
	NoteStatus& status = Get<NoteStatus>(objStatus);
	InputSystem& inputSystem = Get<InputSystem>();
	IMESystem& imeSystem = Get<IMESystem>();

	const bool pressedShift = inputSystem.GetKey(KeyCode::LeftShift) || inputSystem.GetKey(KeyCode::RightShift);
	status.SetSelectExtend(pressedShift);

	// コントロールを押しているときの処理
	const bool pressedCtrl = inputSystem.GetKey(KeyCode::LeftControl) || inputSystem.GetKey(KeyCode::RightControl);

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
		if (pressedCtrl)
		{
			//status.InsertNewLineAtCursorBack()
		}
		else
		{
			status.InsertNewLineAtCursor();
		}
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
	
	if (pressedCtrl)
	{
		if (inputSystem.GetKeyDown(KeyCode::O))
		{
			gemilib::OpenDialogConfig cfg{};
			cfg.title = "テキストファイルを開く";
			cfg.initialPath = ".";
			cfg.defaultExtension = "txt";
			cfg.fileMustExist = true;

			const std::vector<fs::path> files = gemilib::ShowOpenFileDialog(cfg);
			for (const auto& filePath : files)
			{
				std::ifstream ifs(filePath, std::ios::binary);
				if (ifs)
				{
					std::ostringstream oss{};
					oss << ifs.rdbuf();
					std::string content = oss.str();

					// UTF-8 BOM があれば除去
					if (content.size() >= 3 &&
						static_cast<unsigned char>(content[0]) == 0xEF &&
						static_cast<unsigned char>(content[1]) == 0xBB &&
						static_cast<unsigned char>(content[2]) == 0xBF)
					{
						content.erase(0, 3);
					}

					status.SetContent(content);
				}
			}
		}
		if (inputSystem.GetKeyDown(KeyCode::S))
		{
			gemilib::SaveDialogConfig cfg{};
			cfg.title = "テキストファイルの保存";
			cfg.initialPath = ".";
			cfg.defaultFileName = "memo.txt";
			cfg.defaultExtension = "txt";

			if (const auto path = gemilib::ShowSaveFileDialog(cfg))
			{
				std::ofstream ofs(*path, std::ios::binary);
				if (ofs)
				{
					/*constexpr unsigned char bom[] = { 0xEF, 0xBB, 0xBF };
					ofs.write(reinterpret_cast<const char*>(bom), sizeof(bom));*/
					ofs << status.GetContent();
				}
			}
		}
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
		if (inputSystem.GetKeyDown(KeyCode::D))
		{
			/*status.SelectCurrentLine();
			std::string_view lineText = status.GetSelectedText();
			status.ClearSelection();
			status.MoveLineEnd();
			status.InsertNewLineAtCursor();

			status.InsertTextAtCursor(lineText);*/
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