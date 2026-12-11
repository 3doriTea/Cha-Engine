#pragma once

#include <cstdint>
#include <string_view>
#include <vector>

/// @brief Gemini AI が生成したコード群
namespace gemilib
{
	/// @brief UTF-8先頭バイトから1コードポイントのバイト長を返す（不正バイトは1を返す）
	constexpr size_t GetUtf8CharByteLength(const unsigned char _leadByte) noexcept
	{
		if (_leadByte < 0x80)
		{
			return 1;
		}
		if ((_leadByte & 0xE0) == 0xC0)
		{
			return 2;
		}
		if ((_leadByte & 0xF0) == 0xE0)
		{
			return 3;
		}
		if ((_leadByte & 0xF8) == 0xF0)
		{
			return 4;
		}
		return 1;  // 不正なバイト列に対するフォールバック
	}
	
	/// @brief UTF-8文字列をコードポイント単位の string_view 配列に分割する
	std::vector<std::string_view> SplitUtf8CodePoints(const std::string_view _utf8)
	{
		std::vector<std::string_view> chars{};
		chars.reserve(_utf8.size());  // ASCII基準で事前確保（必要に応じて縮小）
	
		size_t i{ 0 };
		while (i < _utf8.size())
		{
			const auto lead{ static_cast<unsigned char>(_utf8[i]) };
			size_t charLen{ GetUtf8CharByteLength(lead) };
	
			// 文字列末尾を越えないようクランプ
			if (i + charLen > _utf8.size())
			{
				charLen = _utf8.size() - i;
			}
	
			chars.emplace_back(_utf8.substr(i, charLen));
			i += charLen;
		}
	
		return chars;
	}
}
