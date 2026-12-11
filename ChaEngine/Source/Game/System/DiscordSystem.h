#pragma once
#include <Base/Base.h>

/// @brief Discord連携用のシステムデータ
struct DiscordSystemData
{
};

/// @brief Discord連携用のシステム
struct DiscordSystem : SystemObjectBase<DiscordSystem, DiscordSystemData>
{
	void Start() override;
	void Update() override;
};
