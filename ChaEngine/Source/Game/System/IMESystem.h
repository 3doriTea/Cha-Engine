#pragma once
#include <Game/Game.h>

/// @brief IMEを操作するシステムのデータ
struct IMESystemData
{
};

/// @brief IMEを操作するシステム
struct IMESystem : SystemObjectBase<IMESystem, IMESystemData>
{
	void Start() override;
	void Update() override;
};
