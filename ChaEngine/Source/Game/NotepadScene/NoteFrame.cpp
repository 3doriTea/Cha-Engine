#include "pch\pch.h"
#include "NoteFrame.h"
#include "NoteCursor.h"
#include "NoteText.h"
#include "NoteStatus.h"
#include "NoteInput.h"
#include "NoteCursorVertical.h"

#include <algorithm>

void NoteFrame::Start()
{
	objNoteStatus = GetScene().Instantiate<NoteStatus>();
	objNoteCursorBegin = GetScene().Instantiate<NoteCursor>();
	objNoteCursorMid = GetScene().Instantiate<NoteCursor>();
	objNoteCursorEnd = GetScene().Instantiate<NoteCursor>();
	objNoteCursorVertical = GetScene().Instantiate<NoteCursorVertical>();
	objNoteText = GetScene().Instantiate<NoteText>(this->ToGameObject());
	objNoteInput = GetScene().Instantiate<NoteInput>(objNoteStatus);

	image.baseColor = Color::WHITE;

	Get<NoteStatus>(objNoteStatus).SetContent("テストテキストTestText\nTestTextテストてきすと");
	Get<NoteText>(objNoteText).SetText(Get<NoteStatus>(objNoteStatus).Data().content);

	changedCallbackId = Get<NoteStatus>(objNoteStatus).AddOnContentChanged([this]
	(std::string_view newText)
	{
		Get<NoteText>(objNoteText).SetText(newText);
	});
	cursorChangedCallbackId = Get<NoteStatus>(objNoteStatus).AddOnCursorChanged([this]
	(uint32_t index)
	{
		auto [begin, end] = GetRect(index);
		Get<NoteCursorVertical>(objNoteCursorVertical).SetCursor(begin, end - begin);
	});
}

std::pair<Vec2, Vec2> NoteFrame::GetRect(const uint32_t index)
{
	NoteStatus& status = Get<NoteStatus>(objNoteStatus);
	const NoteStatusData& statusData = status.Data();
	const NoteTextData& textData = Get<NoteText>(objNoteText).Data();
	D2DManager& d2d = Get<D2DManager>();

	if (statusData.lines.empty())
	{
		const TextMetricsResult emptyMetrics = d2d.GetMasureTextIncludingSpace(textData.font, "", transform.scale);
		return { Vec2{ 0.0f, 0.0f }, Vec2{ 0.0f, emptyMetrics.height } };
	}

	const uint32_t maxLine{ static_cast<uint32_t>(statusData.lines.size() - 1) };
	const uint32_t targetLine{ std::min(status.ConvertToLine(index), maxLine) };
	const uint32_t lineLen{ static_cast<uint32_t>(statusData.lines[targetLine].size()) };
	const uint32_t targetCount{ std::min(status.ConvertToCount(index), lineLen) };

	const uint32_t endCount{ std::min(targetCount + 1u, lineLen) };

	const std::string prefixStr{ status.GetLineSubString(targetLine, 0, targetCount) };
	const std::string throughStr{ status.GetLineSubString(targetLine, 0, endCount) };

	const TextMetricsResult metricsPrefix = d2d.GetMasureTextIncludingSpace(textData.font, prefixStr, transform.scale);
	const TextMetricsResult metricsThrough = d2d.GetMasureTextIncludingSpace(textData.font, throughStr, transform.scale);

	const float lineHeight{ (metricsThrough.height > 0.0f) ? metricsThrough.height : metricsPrefix.height };
	const float topY{ static_cast<float>(targetLine) * lineHeight };
	const float bottomY{ topY + lineHeight };

	return {
		Vec2{ metricsPrefix.width, topY },
		Vec2{ metricsThrough.width, bottomY }
	};
}

void NoteFrame::Update()
{
	NoteStatus& status = Get<NoteStatus>(objNoteStatus);
	NoteStatusData& statusData = status.Data();
	const NoteTextData& textData = Get<NoteText>(objNoteText).Data();
	D2DManager& d2d = Get<D2DManager>();

	auto& cursorBegin = Get<NoteCursor>(objNoteCursorBegin);
	auto& cursorMid = Get<NoteCursor>(objNoteCursorMid);
	auto& cursorEnd = Get<NoteCursor>(objNoteCursorEnd);

	auto clearSelectionCursors = [&]()
	{
		cursorBegin.SetCursor(Vec2::Zero(), Vec2::Zero());
		cursorMid.SetCursor(Vec2::Zero(), Vec2::Zero());
		cursorEnd.SetCursor(Vec2::Zero(), Vec2::Zero());
	};

	if (statusData.selectedCount > 0 && !statusData.lines.empty())
	{
		const uint32_t selBeginIndex{ statusData.selectedBegin };
		const uint32_t selEndIndex{ statusData.selectedBegin + statusData.selectedCount };
		const uint32_t startLine{ status.ConvertToLine(selBeginIndex) };
		const uint32_t endLine{ status.ConvertToLine(selEndIndex) };

		if (startLine >= statusData.lines.size() || endLine >= statusData.lines.size())
		{
			clearSelectionCursors();
		}
		else if (startLine == endLine)
		{
			// 単一行内の選択：Begin のみ使用し、Mid / End はクリア
			const uint32_t lastCharIndex{ selEndIndex - 1u };
			const auto [startPos, _] = GetRect(selBeginIndex);
			const auto [__, endPos] = GetRect(lastCharIndex);

			const Vec2 begin{ startPos.x, startPos.y };
			const Vec2 size{ std::max(0.0f, endPos.x - startPos.x), std::max(0.0f, endPos.y - startPos.y) };

			cursorBegin.SetCursor(begin, size);
			cursorMid.SetCursor(Vec2::Zero(), Vec2::Zero());
			cursorEnd.SetCursor(Vec2::Zero(), Vec2::Zero());
		}
		else
		{
			// 複数行選択：Begin（開始行の途中〜行末）、Mid（中間行全体）、End（終了行の先頭〜途中）
			const uint32_t startLineLen{ static_cast<uint32_t>(statusData.lines[startLine].size()) };
			const uint32_t startCount{ std::min(status.ConvertToCount(selBeginIndex), startLineLen) };

			const uint32_t endLineLen{ static_cast<uint32_t>(statusData.lines[endLine].size()) };
			const uint32_t endCount{ std::min(status.ConvertToCount(selEndIndex), endLineLen) };

			// 1行の高さを基準文字列から取得
			const TextMetricsResult baseMetrics = d2d.GetMasureTextIncludingSpace(textData.font, " ", transform.scale);
			const float lineHeight{ baseMetrics.height };
			const float newlineMarginWidth{ baseMetrics.width }; // 改行選択の視覚的表現（1スペース分）

			// 1. 開始行（startLine）：startCount から行末（+ 改行分）まで
			const std::string startPrefixStr{ status.GetLineSubString(startLine, 0, startCount) };
			const std::string startFullStr{ status.GetLineSubString(startLine, 0, startLineLen) };
			const float startBeginX{ d2d.GetMasureTextIncludingSpace(textData.font, startPrefixStr, transform.scale).width };
			const float startEndX{ d2d.GetMasureTextIncludingSpace(textData.font, startFullStr, transform.scale).width + newlineMarginWidth };

			cursorBegin.SetCursor(
				Vec2{ startBeginX, static_cast<float>(startLine) * lineHeight },
				Vec2{ std::max(0.0f, startEndX - startBeginX), lineHeight });

			// 2. 中間行（startLine + 1 〜 endLine - 1）：複数行を1つの矩形でカバー
			if (endLine > startLine + 1u)
			{
				const uint32_t midLineCount{ endLine - startLine - 1u };
				float maxMidWidth{ newlineMarginWidth };
				for (uint32_t l = startLine + 1u; l < endLine; ++l)
				{
					const uint32_t len{ static_cast<uint32_t>(statusData.lines[l].size()) };
					const std::string lineStr{ status.GetLineSubString(l, 0, len) };
					const float w{ d2d.GetMasureTextIncludingSpace(textData.font, lineStr, transform.scale).width + newlineMarginWidth };
					maxMidWidth = std::max(maxMidWidth, w);
				}

				cursorMid.SetCursor(
					Vec2{ 0.0f, static_cast<float>(startLine + 1u) * lineHeight },
					Vec2{ maxMidWidth, static_cast<float>(midLineCount) * lineHeight });
			}
			else
			{
				cursorMid.SetCursor(Vec2::Zero(), Vec2::Zero());
			}

			// 3. 終了行（endLine）：行頭（0.0f）から endCount まで
			if (endCount > 0)
			{
				const std::string endPrefixStr{ status.GetLineSubString(endLine, 0, endCount) };
				const float endWidth{ d2d.GetMasureTextIncludingSpace(textData.font, endPrefixStr, transform.scale).width };

				cursorEnd.SetCursor(
					Vec2{ 0.0f, static_cast<float>(endLine) * lineHeight },
					Vec2{ endWidth, lineHeight });
			}
			else
			{
				cursorEnd.SetCursor(Vec2::Zero(), Vec2::Zero());
			}
		}
	}
	else
	{
		clearSelectionCursors();
	}

	ImGui::Begin("NoteFrame");

	ImGui::Text("count : %d", statusData.count);
	ImGui::Text("line : %d", statusData.line);
	ImGui::Text("index : %d", statusData.index);
	ImGui::Text("scroll : %d", statusData.scroll);
	ImGui::Text("selectedBegin : %d", statusData.selectedBegin);
	ImGui::Text("selectedCount : %d", statusData.selectedCount);
	ImGui::Text("isSelect : %s", statusData.isSelect ? "true" : "false");

	ImGui::End();
}