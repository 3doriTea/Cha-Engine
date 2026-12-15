#include "pch\pch.h"
#include "NoteStatus.h"

#include <algorithm>

namespace
{
	// 各行が plane 上で占有する文字数（改行区切りの \n 1文字分を含む。最終行は改行なし）
	uint32_t GetLineSpanInPlane(const std::vector<uint32_t>& countsInLine, const std::size_t lineIdx) noexcept
	{
		const uint32_t lineCount{ countsInLine[lineIdx] };
		const bool hasNewline{ (lineIdx + 1) < countsInLine.size() };
		return lineCount + (hasNewline ? 1u : 0u);
	}

	// 1 UTF-8 文字の表示幅を返す（ASCII 1バイトは 1、日本語などのマルチバイト文字は 2）
	constexpr uint32_t GetCharDisplayWidth(const std::string_view _ch) noexcept
	{
		if (_ch.empty())
		{
			return 0;
		}
		const auto lead = static_cast<unsigned char>(_ch.front());
		return (lead < 0x80) ? 1u : 2u;
	}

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

CallbackId NoteStatus::AddOnContentChanged(ContentChangedCallback _callback)
{
	if (!_callback)
	{
		return 0;
	}

	const CallbackId id{ nextCallbackId_++ };
	onContentChangedCallbacks_.push_back(CallbackEntry<ContentChangedCallback>{ id, std::move(_callback) });
	return id;
}

CallbackId NoteStatus::AddOnCursorChanged(CursorChangedCallback _callback)
{
	if (!_callback)
	{
		return 0;
	}

	const CallbackId id{ nextCallbackId_++ };
	onCursorChangedCallbacks_.push_back(CallbackEntry<CursorChangedCallback>{ id, std::move(_callback) });
	return id;
}

bool NoteStatus::RemoveOnContentChanged(const CallbackId _id)
{
	const auto it = std::remove_if(
		onContentChangedCallbacks_.begin(),
		onContentChangedCallbacks_.end(),
		[_id](const CallbackEntry<ContentChangedCallback>& entry) { return entry.id == _id; });

	if (it == onContentChangedCallbacks_.end())
	{
		return false;
	}

	onContentChangedCallbacks_.erase(it, onContentChangedCallbacks_.end());
	return true;
}

bool NoteStatus::RemoveOnCursorChanged(const CallbackId _id)
{
	const auto it = std::remove_if(
		onCursorChangedCallbacks_.begin(),
		onCursorChangedCallbacks_.end(),
		[_id](const CallbackEntry<CursorChangedCallback>& entry) { return entry.id == _id; });

	if (it == onCursorChangedCallbacks_.end())
	{
		return false;
	}

	onCursorChangedCallbacks_.erase(it, onCursorChangedCallbacks_.end());
	return true;
}

void NoteStatus::ClearOnContentChanged()
{
	onContentChangedCallbacks_.clear();
}

void NoteStatus::ClearOnCursorChanged()
{
	onCursorChangedCallbacks_.clear();
}

void NoteStatus::NotifyContentChanged() const
{
	std::vector<ContentChangedCallback> snapshot;
	snapshot.reserve(onContentChangedCallbacks_.size());
	for (const auto& entry : onContentChangedCallbacks_)
	{
		if (entry.callback)
		{
			snapshot.push_back(entry.callback);
		}
	}

	for (const auto& cb : snapshot)
	{
		cb(content);
	}
}

void NoteStatus::NotifyCursorChanged() const
{
	std::vector<CursorChangedCallback> snapshot;
	snapshot.reserve(onCursorChangedCallbacks_.size());
	for (const auto& entry : onCursorChangedCallbacks_)
	{
		if (entry.callback)
		{
			snapshot.push_back(entry.callback);
		}
	}

	for (const auto& cb : snapshot)
	{
		cb(index);
	}
}

void NoteStatus::ApplyContentUpdate(
	const std::string_view _content,
	const uint32_t _targetCursorIndex,
	const bool _clearSelection)
{
	content = _content;
	plane = SplitUTF8CodepointsWithIndexAndSize(content);
	lines = SplitUTF8LinesAndCodepoints(content);

	countsInLine.resize(lines.size());
	widthsInLine.resize(lines.size());
	for (std::size_t i = 0; i < lines.size(); ++i)
	{
		countsInLine[i] = static_cast<uint32_t>(lines[i].size());
		widthsInLine[i] = CalcLineWidthUpTo(static_cast<uint32_t>(i), countsInLine[i]);
	}

	SetCursorIndex(_targetCursorIndex);
	preferredCount_ = count;

	if (_clearSelection)
	{
		ClearSelection();
	}

	NotifyContentChanged();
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

	if (!countsInLine.empty())
	{
		if (line > 0)
		{
			const uint32_t targetLine{ line - 1 };
			const uint32_t targetCount{ FindCharCountByDisplayWidth(targetLine, preferredWidth_) };
			SetCursorIndex(ConvertToIndex(targetLine, targetCount));
			count = targetCount;
		}
		else
		{
			MoveLineHome();
		}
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
			const uint32_t targetCount{ FindCharCountByDisplayWidth(targetLine, preferredWidth_) };
			SetCursorIndex(ConvertToIndex(targetLine, targetCount));
			count = targetCount;
		}
		else
		{
			MoveLineEnd();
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
	preferredWidth_ = CalcLineWidthUpTo(line, count);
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
	preferredWidth_ = CalcLineWidthUpTo(line, count);
	UpdateSelectionAfterMove();
}

void NoteStatus::MoveLineHome()
{
	if (!selectExtend_ && (isSelect || selectedCount > 0))
	{
		ClearSelection();
		return;
	}

	PrepareSelectionBeforeMove();

	if (!countsInLine.empty() && line < countsInLine.size())
	{
		SetCursorIndex(ConvertToIndex(line, 0u));
	}

	preferredCount_ = count;
	preferredWidth_ = CalcLineWidthUpTo(line, count);
	UpdateSelectionAfterMove();
}

void NoteStatus::MoveLineEnd()
{
	if (!selectExtend_ && (isSelect || selectedCount > 0))
	{
		ClearSelection();
		return;
	}

	PrepareSelectionBeforeMove();

	if (!countsInLine.empty() && line < countsInLine.size())
	{
		const uint32_t lineEndCount{ countsInLine[line] };
		SetCursorIndex(ConvertToIndex(line, lineEndCount));
	}

	preferredCount_ = count;
	preferredWidth_ = CalcLineWidthUpTo(line, count);
	UpdateSelectionAfterMove();
}

void NoteStatus::MoveDocumentStart()
{
	if (!selectExtend_ && (isSelect || selectedCount > 0))
	{
		ClearSelection();
		return;
	}

	PrepareSelectionBeforeMove();

	SetCursorIndex(0u);
	preferredCount_ = count;
	preferredWidth_ = CalcLineWidthUpTo(line, count);
	UpdateSelectionAfterMove();
}

void NoteStatus::MoveDocumentEnd()
{
	if (!selectExtend_ && (isSelect || selectedCount > 0))
	{
		ClearSelection();
		return;
	}

	PrepareSelectionBeforeMove();

	const uint32_t docEndIndex{ static_cast<uint32_t>(plane.size()) };
	SetCursorIndex(docEndIndex);
	preferredCount_ = count;
	preferredWidth_ = CalcLineWidthUpTo(line, count);
	UpdateSelectionAfterMove();
}

void NoteStatus::SelectAll()
{
	if (plane.empty())
	{
		ClearSelection();
		return;
	}

	const uint32_t docEndIndex{ static_cast<uint32_t>(plane.size()) };
	SetCursorIndex(docEndIndex);
	preferredCount_ = count;
	preferredWidth_ = CalcLineWidthUpTo(line, count);

	selectionAnchor_ = 0u;
	selectedBegin = 0u;
	selectedCount = docEndIndex;
	isSelect = true;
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
	ApplyContentUpdate(_content, index, true);
}

void NoteStatus::SetCursorIndex(const uint32_t _index)
{
	const uint32_t maxIndex{ static_cast<uint32_t>(plane.size()) };
	const uint32_t nextIndex{ std::min(_index, maxIndex) };
	const bool cursorChanged{ nextIndex != index };

	index = nextIndex;
	line = ConvertToLine(index);
	count = ConvertToCount(index);

	if (cursorChanged)
	{
		NotifyCursorChanged();
	}
}

uint32_t NoteStatus::ConvertToLine(const uint32_t _index) const
{
	if (countsInLine.empty())
	{
		return 0;
	}

	uint32_t remaining{ _index };
	for (std::size_t i = 0; i < countsInLine.size(); ++i)
	{
		const uint32_t span{ GetLineSpanInPlane(countsInLine, i) };
		const uint32_t lineCount{ countsInLine[i] };

		// 行内文字範囲 [0, lineCount] 内ならこの行（改行文字自体もその行末の次の位置として扱う）
		if (remaining <= lineCount || (i + 1) == countsInLine.size())
		{
			return static_cast<uint32_t>(i);
		}
		remaining -= span;
	}

	return static_cast<uint32_t>(countsInLine.size() - 1);
}

uint32_t NoteStatus::ConvertToCount(const uint32_t _index) const
{
	if (countsInLine.empty())
	{
		return 0;
	}

	uint32_t remaining{ _index };
	for (std::size_t i = 0; i < countsInLine.size(); ++i)
	{
		const uint32_t span{ GetLineSpanInPlane(countsInLine, i) };
		const uint32_t lineCount{ countsInLine[i] };

		if (remaining <= lineCount)
		{
			return remaining;
		}
		if ((i + 1) == countsInLine.size())
		{
			return std::min(remaining, lineCount);
		}
		remaining -= span;
	}

	return countsInLine.back();
}

uint32_t NoteStatus::ConvertToIndex(const uint32_t _line, const uint32_t _count) const
{
	if (countsInLine.empty() || _line >= countsInLine.size())
	{
		return 0;
	}

	uint32_t totalIndex{ 0 };
	for (std::size_t i = 0; i < static_cast<std::size_t>(_line); ++i)
	{
		totalIndex += GetLineSpanInPlane(countsInLine, i);
	}

	const uint32_t lineCount{ countsInLine[_line] };
	const uint32_t clampedCount{ std::min(_count, lineCount) };
	return totalIndex + clampedCount;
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

void NoteStatus::EraseRange(const uint32_t _beginChar, const uint32_t _charCount)
{
	if (_charCount == 0 || plane.empty())
	{
		return;
	}

	const uint32_t planeSize{ static_cast<uint32_t>(plane.size()) };
	const uint32_t startChar{ std::min(_beginChar, planeSize) };
	const uint32_t endChar{ std::min(startChar + _charCount, planeSize) };
	if (startChar >= endChar)
	{
		return;
	}

	const std::size_t startByte{ static_cast<std::size_t>(std::get<1>(plane[startChar])) };
	const std::size_t endByte{ (endChar < plane.size())
		? static_cast<std::size_t>(std::get<1>(plane[endChar]))
		: content.size() };

	std::string nextContent{ content };
	nextContent.erase(startByte, endByte - startByte);
	ApplyContentUpdate(nextContent, startChar, true);
}

uint32_t NoteStatus::InsertTextAt(const uint32_t _charIndex, const std::string_view _utf8Text)
{
	if (_utf8Text.empty())
	{
		return std::min(_charIndex, static_cast<uint32_t>(plane.size()));
	}

	const uint32_t clampedIndex{ std::min(_charIndex, static_cast<uint32_t>(plane.size())) };
	const std::size_t insertByte{ (clampedIndex < plane.size())
		? static_cast<std::size_t>(std::get<1>(plane[clampedIndex]))
		: content.size() };

	std::string nextContent{ content };
	nextContent.insert(insertByte, _utf8Text);

	const std::size_t insertedCharCount{ SplitUTF8Codepoints(_utf8Text).size() };
	const uint32_t nextIndex{ clampedIndex + static_cast<uint32_t>(insertedCharCount) };

	ApplyContentUpdate(nextContent, nextIndex, true);
	return index;
}

void NoteStatus::InsertTextAtCursor(const std::string_view _utf8Text)
{
	if (_utf8Text.empty())
	{
		return;
	}

	uint32_t targetIndex{ index };
	if (selectedCount > 0)
	{
		targetIndex = std::min(selectedBegin, static_cast<uint32_t>(plane.size()));
		EraseRange(selectedBegin, selectedCount);
		ClearSelection();
	}

	InsertTextAt(targetIndex, _utf8Text);
}

void NoteStatus::Backspace()
{
	if (selectedCount > 0)
	{
		EraseRange(selectedBegin, selectedCount);
		ClearSelection();
		return;
	}

	if (index > 0 && !plane.empty())
	{
		EraseRange(index - 1, 1);
		ClearSelection();
	}
}

void NoteStatus::DeleteForward()
{
	if (selectedCount > 0)
	{
		EraseRange(selectedBegin, selectedCount);
		ClearSelection();
		return;
	}

	if (index < plane.size() && !plane.empty())
	{
		EraseRange(index, 1);
		ClearSelection();
	}
}

void NoteStatus::InsertNewLineAtCursor()
{
	InsertTextAtCursor("\n");
}

std::string_view NoteStatus::GetSelectedText() const noexcept
{
	if (!isSelect || selectedCount == 0 || plane.empty())
	{
		return {};
	}

	const uint32_t planeSize{ static_cast<uint32_t>(plane.size()) };
	const uint32_t startChar{ std::min(selectedBegin, planeSize) };
	const uint32_t endChar{ std::min(startChar + selectedCount, planeSize) };
	if (startChar >= endChar)
	{
		return {};
	}

	const std::size_t startByte{ static_cast<std::size_t>(std::get<1>(plane[startChar])) };
	const std::size_t endByte{ (endChar < plane.size())
		? static_cast<std::size_t>(std::get<1>(plane[endChar]))
		: content.size() };

	if (startByte > content.size() || endByte > content.size() || startByte >= endByte)
	{
		return {};
	}

	return std::string_view{ content }.substr(startByte, endByte - startByte);
}

void NoteStatus::SelectCurrentLine()
{
	if (countsInLine.empty() || line >= countsInLine.size())
	{
		ClearSelection();
		return;
	}

	const uint32_t lineBegin{ ConvertToIndex(line, 0) };
	const uint32_t lineLength{ countsInLine[line] };
	const uint32_t lineEnd{ lineBegin + lineLength };

	SetCursorIndex(lineEnd);
	preferredCount_ = count;

	selectionAnchor_ = lineBegin;
	selectedBegin = lineBegin;
	selectedCount = lineLength;
	isSelect = (selectedCount > 0);
}


void NoteStatus::InsertNewLineAboveCursor()
{
	ClearSelection();
	const uint32_t lineBegin{ ConvertToIndex(line, 0u) };
	InsertTextAt(lineBegin, "\n");
	// 挿入した改行の前（新しくできた上の空行の先頭）にカーソルを置く
	SetCursorIndex(lineBegin);
	preferredCount_ = count;
	preferredWidth_ = CalcLineWidthUpTo(line, count);
}

void NoteStatus::DuplicateSelectionOrLine()
{
	if (isSelect && selectedCount > 0)
	{
		// InsertTextAt 内で content が再確保される前に std::string へコピーする
		const std::string selectedCopy{ GetSelectedText() };
		const uint32_t insertPos{ std::min(selectedBegin + selectedCount, static_cast<uint32_t>(plane.size())) };
		InsertTextAt(insertPos, selectedCopy);
		return;
	}

	if (countsInLine.empty() || line >= countsInLine.size())
	{
		return;
	}

	const uint32_t currentCount{ count };
	const uint32_t lineLength{ countsInLine[line] };
	const uint32_t lineEndIndex{ ConvertToIndex(line, lineLength) };
	const std::string lineText{ GetLineSubString(line, 0u, lineLength) };

	std::string insertStr{ "\n" };
	insertStr += lineText;

	InsertTextAt(lineEndIndex, insertStr);

	// 複製された下の行の元の列位置にカーソルを合わせる
	const uint32_t duplicatedLine{ line };
	SetCursorIndex(ConvertToIndex(duplicatedLine, currentCount));
	preferredCount_ = count;
	preferredWidth_ = CalcLineWidthUpTo(line, count);
}


uint32_t NoteStatus::CalcLineWidthUpTo(const uint32_t _line, const uint32_t _charCount) const
{
	if (_line >= lines.size())
	{
		return 0;
	}

	const auto& lineChars = lines[_line];
	const uint32_t endChar{ std::min(_charCount, static_cast<uint32_t>(lineChars.size())) };
	uint32_t width{ 0 };
	for (uint32_t i = 0; i < endChar; ++i)
	{
		width += GetCharDisplayWidth(lineChars[i]);
	}
	return width;
}

uint32_t NoteStatus::FindCharCountByDisplayWidth(const uint32_t _line, const uint32_t _targetWidth) const
{
	if (_line >= lines.size())
	{
		return 0;
	}

	const auto& lineChars = lines[_line];
	uint32_t accWidth{ 0 };
	uint32_t charIdx{ 0 };

	while (charIdx < lineChars.size())
	{
		const uint32_t w{ GetCharDisplayWidth(lineChars[charIdx]) };
		if (accWidth + w > _targetWidth)
		{
			break;
		}
		accWidth += w;
		++charIdx;
	}

	return charIdx;
}
