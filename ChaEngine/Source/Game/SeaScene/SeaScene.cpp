#include "pch\pch.h"
#include "SeaScene.h"
#include <Game/Common/GameManager.h>
#include <Game/Common/Sea.h>
#include <Game/Common/DebugCamera.h>
#include <Game/Common/Sky.h>

void SeaScene::Start()
{
	Instantiate<GameManager>();
	Instantiate<Sky>();

	Instantiate<DebugCamera>();

	objSea = Instantiate<Sea>();
}
