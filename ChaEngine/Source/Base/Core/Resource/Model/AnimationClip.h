#pragma once
#include <string>

namespace cha
{
	/// @brief アニメーション単体の情報
	struct AnimationClip
	{
		std::string name{};  ///< アニメーション名
		float duration{};    ///< 再生秒数
	};
}  // namespace cha