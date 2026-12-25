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

	/// @brief 変換する
	json Convert(Resource<Svg>& _svg);

	/// @brief タグ名を取得する
	/// @param _elem SVG要素
	/// @return タグ名
	std::string GetTagName(ComPtr<ID2D1SvgElement> _elem);
	/// @brief Id名を取得する
	/// @param _elem SVG要素
	/// @return Id名
	std::string GetIdName(ComPtr<ID2D1SvgElement> _elem);

	/// @brief SVGの要素をjsonにダンプする
	/// @param _elem svg要素
	/// @return json
	json DumpSvgElement(ComPtr<ID2D1SvgElement> _elem);
};
