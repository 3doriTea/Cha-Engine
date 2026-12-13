#include "pch\pch.h"
#include "NoteStatus.h"

#include <algorithm>

namespace
{
	// UTF-8 の1コードポイントのバイト長を返す（不正シーケンス時は最低1バイト進める）
	constexpr std::size_t GetUTF8CharLength(unsigned char lead) noexcept
	{
		if ((lead & 0x80) == 0x00) return 1; // 0xxxxxxx
		if ((lead & 0xE0) == 0xC0) return 2; // 110xxxxx
		if ((lead & 0xF0) == 0xE0) return 3; // 1110xxxx
		if ((lead & 0xF8) == 0xF0) return 4; // 11110xxx
		return 1; // 不正な先頭バイトや後続バイトのフォールバック
	}

	std::vector<std::string_view> SplitUTF8Codepoints(std::string_view sv)
	{
		std::vector<std::string_view> result;
		std::size_t i = 0;
		while (i < sv.size())
		{
			const auto lead = static_cast<unsigned char>(sv[i]);
			std::size_t len = GetUTF8CharLength(lead);
			if (i + len > sv.size())
			{
				// 末尾が途中で切れている場合の安全策
				len = sv.size() - i;
			}
			result.emplace_back(sv.substr(i, len));
			i += len;
		}
		return result;
	}

	std::vector<std::tuple<std::string_view, uint32_t, uint32_t>> SplitUTF8CodepointsWithIndexAndSize(std::string_view sv)
	{
		std::vector<std::tuple<std::string_view, uint32_t, uint32_t>> result{};
		std::size_t i = 0;
		while (i < sv.size())
		{
			const auto lead = static_cast<unsigned char>(sv[i]);
			std::size_t len = GetUTF8CharLength(lead);
			if (i + len > sv.size())
			{
				// 末尾が途中で切れている場合の安全策
				len = sv.size() - i;
			}
			result.emplace_back(sv.substr(i, len), static_cast<uint32_t>(i), static_cast<uint32_t>(len));
			i += len;
		}
		return result;
	}

	// 改行（\n または \r\n）で各行に分割し、さらに各行を UTF-8 文字単位の vector にする
	std::vector<std::vector<std::string_view>> SplitUTF8LinesAndCodepoints(std::string_view sv)
	{
		std::vector<std::vector<std::string_view>> lines;
		std::size_t lineStart{ 0 };

		for (std::size_t i = 0; i < sv.size(); ++i)
		{
			if (sv[i] == '\n')
			{
				std::size_t lineEnd{ i };
				// CRLF (\r\n) の場合は直前の \r も行末から除外
				if (lineEnd > lineStart && sv[lineEnd - 1] == '\r')
				{
					--lineEnd;
				}
				lines.emplace_back(SplitUTF8Codepoints(sv.substr(lineStart, lineEnd - lineStart)));
				lineStart = i + 1;
			}
		}

		// 末尾に \n がない最終行の処理
		if (lineStart <= sv.size())
		{
			std::size_t lineEnd{ sv.size() };
			if (lineEnd > lineStart && sv[lineEnd - 1] == '\r')
			{
				--lineEnd;
			}
			lines.emplace_back(SplitUTF8Codepoints(sv.substr(lineStart, lineEnd - lineStart)));
		}

		return lines;
	}
}

void NoteStatus::PrepareSelectionBeforeMove()
{
	if (!selectExtend_)
	{
		return;
	}

	// 選択範囲がない状態から Shift 移動を始める場合のみ、移動前の index を起点にする
	if (selectedCount == 0)
	{
		selectionAnchor_ = index;
	}
}

void NoteStatus::UpdateSelectionAfterMove()
{
	if (!selectExtend_)
	{
		ClearSelection();
		return;
	}

	const uint32_t start{ std::min(selectionAnchor_, index) };
	const uint32_t end{ std::max(selectionAnchor_, index) };
	selectedBegin = start;
	selectedCount = end - start;
	isSelect = (selectedCount > 0);
}

void NoteStatus::MoveUp()
{
	if (!selectExtend_ && (isSelect || selectedCount > 0))
	{
		ClearSelection();
		return;
	}

	PrepareSelectionBeforeMove();

	if (!countsInLine.empty() && line > 0)
	{
		const uint32_t targetLine{ line - 1 };
		const uint32_t targetCount{ std::min(preferredCount_, countsInLine[targetLine]) };
		SetCursorIndex(ConvertToIndex(targetLine, targetCount));
		count = targetCount;
	}

	UpdateSelectionAfterMove();
}

void NoteStatus::MoveDown()
{
	if (!selectExtend_ && (isSelect || selectedCount > 0))
	{
		ClearSelection();
		return;
	}

	PrepareSelectionBeforeMove();

	if (!countsInLine.empty())
	{
		const uint32_t maxLine{ static_cast<uint32_t>(countsInLine.size() - 1) };
		if (line < maxLine)
		{
			const uint32_t targetLine{ line + 1 };
			const uint32_t targetCount{ std::min(preferredCount_, countsInLine[targetLine]) };
			SetCursorIndex(ConvertToIndex(targetLine, targetCount));
			count = targetCount;
		}
	}

	UpdateSelectionAfterMove();
}

void NoteStatus::MoveLeft()
{
	if (!selectExtend_ && (isSelect || selectedCount > 0))
	{
		ClearSelection();
		return;
	}

	PrepareSelectionBeforeMove();

	if (index > 0)
	{
		SetCursorIndex(index - 1);
	}

	preferredCount_ = count;
	UpdateSelectionAfterMove();
}

void NoteStatus::MoveRight()
{
	if (!selectExtend_ && (isSelect || selectedCount > 0))
	{
		ClearSelection();
		return;
	}

	PrepareSelectionBeforeMove();

	const uint32_t maxIndex{ static_cast<uint32_t>(plane.size()) };
	if (index < maxIndex)
	{
		SetCursorIndex(index + 1);
	}

	preferredCount_ = count;
	UpdateSelectionAfterMove();
}

void NoteStatus::SetSelectExtend(const bool _extend)
{
	selectExtend_ = _extend;
}

void NoteStatus::ClearSelection()
{
	isSelect = false;
	selectedBegin = index;
	selectedCount = 0;
	selectionAnchor_ = index;
}


void NoteStatus::SetContent(const std::string_view _content)
{
	content = _content;
	plane = SplitUTF8CodepointsWithIndexAndSize(content);
	lines = SplitUTF8LinesAndCodepoints(content);

	countsInLine.resize(lines.size());
	for (std::size_t i = 0; i < lines.size(); ++i)
	{
		countsInLine[i] = static_cast<uint32_t>(lines[i].size());
	}

	SetCursorIndex(index);
	ClearSelection();
}


void NoteStatus::SetCursorIndex(const uint32_t _index)
{
	const uint32_t maxIndex{ static_cast<uint32_t>(plane.size()) };
	index = std::min(_index, maxIndex);
	line = ConvertToLine(index);
	count = ConvertToCount(index);
}

uint32_t NoteStatus::ConvertToLine(const uint32_t _index) const
{
	if (countsInLine.empty())
	{
		return 0;
	}

	int32_t remaining{ static_cast<int32_t>(_index) };
	for (std::size_t i = 0; i < countsInLine.size(); ++i)
	{
		const int32_t lineCount{ static_cast<int32_t>(countsInLine[i]) };
		if (remaining < lineCount)
		{
			return static_cast<uint32_t>(i);
		}
		remaining -= lineCount;
	}

	return static_cast<uint32_t>(countsInLine.size() - 1);
}

uint32_t NoteStatus::ConvertToCount(const uint32_t _index) const
{
	if (countsInLine.empty())
	{
		return 0;
	}

	int32_t remaining{ static_cast<int32_t>(_index) };
	for (std::size_t i = 0; i < countsInLine.size(); ++i)
	{
		const int32_t lineCount{ static_cast<int32_t>(countsInLine[i]) };
		if (remaining < lineCount)
		{
			return static_cast<uint32_t>(std::max<int32_t>(0, remaining));
		}
		remaining -= lineCount;
	}

	return countsInLine.back();
}

uint32_t NoteStatus::ConvertToIndex(const uint32_t _line, const uint32_t _count) const
{
	if (countsInLine.empty() || _line >= countsInLine.size())
	{
		return 0;
	}

	int32_t totalCount{ 0 };
	for (std::size_t i = 0; i < static_cast<std::size_t>(_line); ++i)
	{
		totalCount += static_cast<int32_t>(countsInLine[i]);
	}

	const int32_t lineCount{ static_cast<int32_t>(countsInLine[_line]) };
	const int32_t clampedCount{ std::clamp(static_cast<int32_t>(_count), int32_t{ 0 }, lineCount) };
	return static_cast<uint32_t>(totalCount + clampedCount);
}

std::string NoteStatus::GetLineSubString(const uint32_t _line, const uint32_t _startChar, const uint32_t _charCount) const
{
	if (_line >= lines.size())
	{
		return {};
	}

	const auto& lineChars = lines[_line];
	const uint32_t lineLen{ static_cast<uint32_t>(lineChars.size()) };
	const uint32_t start{ std::min(_startChar, lineLen) };
	const uint32_t end{ std::min(start + _charCount, lineLen) };

	std::string out;
	for (uint32_t i = start; i < end; ++i)
	{
		out.append(lineChars[i]);
	}
	return out;
}