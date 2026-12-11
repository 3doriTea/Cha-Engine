#include "pch\pch.h"
#include "NotepadScene.h"
#include "NoteFrame.h"
#include <Game/Common/GameManager.h>

void NotepadScene::Start()
{
	Instantiate<GameManager>();

	Instantiate<NoteFrame>();
}
