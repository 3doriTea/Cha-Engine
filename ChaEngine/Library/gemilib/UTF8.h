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
	inline static std::vector<std::string_view> SplitUtf8CodePoints(const std::string_view _utf8)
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

	// UTF-16 (std::wstring) -> UTF-8 (std::string) 変換
	inline static std::string WideToUTF8(const std::wstring_view ws)
	{
		if (ws.empty())
		{
			return {};
		}

		const int needed = WideCharToMultiByte(
			CP_UTF8,
			0,
			ws.data(),
			static_cast<int>(ws.size()),
			nullptr,
			0,
			nullptr,
			nullptr);
		if (needed <= 0)
		{
			return {};
		}

		std::string result(static_cast<std::size_t>(needed), '\0');
		WideCharToMultiByte(
			CP_UTF8,
			0,
			ws.data(),
			static_cast<int>(ws.size()),
			result.data(),
			needed,
			nullptr,
			nullptr);
		return result;
	}

	inline static std::wstring UTF8ToWide(const std::string_view _utf8)
	{
		if (_utf8.empty())
		{
			return {};
		}

		const int needed = MultiByteToWideChar(
			CP_UTF8,
			0,
			_utf8.data(),
			static_cast<int>(_utf8.size()),
			nullptr,
			0);
		if (needed <= 0)
		{
			return {};
		}

		std::wstring wide(static_cast<std::size_t>(needed), L'\0');
		MultiByteToWideChar(
			CP_UTF8,
			0,
			_utf8.data(),
			static_cast<int>(_utf8.size()),
			wide.data(),
			needed);
		return wide;
	}

	/// @brief Figma SVG が UTF-8 バイト列をそのまま Unicode 値(0x00-0xFF)に展開してしまった wstring を正しい UTF-8
	/// string に戻す
	inline static std::string DecodeFigmaSvgIdToUTF8(
		const std::wstring_view _rawId)
	{
		if (_rawId.empty())
		{
			return {};
		}

		// 1. まずはすでに 0x00〜0xFF のバイト列としてデコードされているか判定
		// （例: L"\u00E3\u0081\u00AF" -> バイト列 {0xE3, 0x81, 0xAF} -> "は"）
		bool isLatin1Bytes{ true };
		for (const wchar_t ch : _rawId)
		{
			if (static_cast<uint32_t>(ch) > 0xFFu)
			{
				isLatin1Bytes = false;
				break;
			}
		}

		if (isLatin1Bytes)
		{
			std::string bytes{};
			bytes.reserve(_rawId.size());
			for (const wchar_t ch : _rawId)
			{
				bytes.push_back(static_cast<char>(static_cast<uint8_t>(ch)));
			}

			// 念のため UTF-8 として妥当か確認（不正なら通常の WideToUTF8 にフォールバック）
			if (!bytes.empty() && MultiByteToWideChar(
				CP_UTF8,
				MB_ERR_INVALID_CHARS,
				bytes.data(),
				static_cast<int>(bytes.size()),
				nullptr,
				0) > 0)
			{
				return bytes;
			}
		}

		// 2. もし通常の日本語（すでに正しく UTF-16 になっている場合）ならそのまま変換
		return WideToUTF8(_rawId);
	}
}
