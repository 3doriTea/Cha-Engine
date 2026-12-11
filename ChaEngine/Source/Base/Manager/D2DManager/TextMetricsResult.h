#pragma once

namespace cha
{
	/// @brief テキスト描画時のレイアウト情報
	struct TextMetricsResult
	{
		float width{};         ///< レイアウト後の幅(DPI)
		float height{};        ///< レイアウト後の高さ(DPI)
		uint32_t lineCount{};  ///< 行数
	};
}
