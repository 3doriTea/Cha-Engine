#pragma once
#include <Game/Game.h>

/// @brief Chagui変換のデータ
struct ChaguiConverterData
{
	Resource<Svg> svg{ "cutline_video_editing_workspace.svg" };
	fs::path outJson{ "cutline_video_editing_workspace.json" };
};

/// @brief Chagui変換
struct ChaguiConverter : ObjectBase< ChaguiConverterData>
{
	/// @brief 開始処理
	void Start() override;
	/// @brief 更新処理
	void Update() override;
};
