#include "pch\pch.h"
#include "ChaguiConverterScene.h"
#include <Game/Common/GameManager.h>
#include "ChaguiConverter.h"

void ChaguiConverterScene::Start()
{
	Instantiate<GameManager>();

	Instantiate<ChaguiConverter>();
}
