#include "pch\pch.h"
#include "SeaScene.h"
#include <Game/Common/GameManager.h>
#include <Game/Common/Sea.h>
#include <Game/PlayScene/DebugCamera.h>

void SeaScene::Start()
{
	Instantiate<GameManager>();

	Instantiate<DebugCamera>();

	objSea = Instantiate<Sea>();
}
