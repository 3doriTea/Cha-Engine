#include "pch\pch.h"
#include "SeaScene.h"
#include <Game/Common/GameManager.h>
#include <Game/Common/Sea.h>

void SeaScene::Start()
{
	Instantiate<GameManager>();

	objSea = Instantiate<Sea>();
}
