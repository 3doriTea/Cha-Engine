#include "pch\pch.h"
#include "NoteInput.h"
#include "NoteStatus.h"

void NoteInput::Update()
{
	NoteStatus& status = Get<NoteStatus>(objStatus);
	InputSystem& inputSystem = Get<InputSystem>();

	const bool pressedShift = inputSystem.GetKey(KeyCode::LeftShift) || inputSystem.GetKey(KeyCode::RightShift);
	status.SetSelectExtend(pressedShift);

	if (inputSystem.GetKeyDown(KeyCode::Left))
	{
		status.MoveLeft();
	}
	if (inputSystem.GetKeyDown(KeyCode::Right))
	{
		status.MoveRight();
	}
	if (inputSystem.GetKeyDown(KeyCode::Up))
	{
		status.MoveUp();
	}
	if (inputSystem.GetKeyDown(KeyCode::Down))
	{
		status.MoveDown();
	}
}