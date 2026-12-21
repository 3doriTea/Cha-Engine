#pragma once
#include <Game/Game.h>

/// @brief タイムラインUIのデータ
struct TimeLineData
{
	Component<UITransform> transform{};  ///< UI座標系
};

/// @brief タイムラインUI
struct TimeLine : ObjectBase<TimeLineData>
{
	void Start() override;
};
