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
	objNoteCursor = GetScene().Instantiate<NoteCursor>();
	objNoteCursorVertical = GetScene().Instantiate<NoteCursorVertical>();
	objNoteText = GetScene().Instantiate<NoteText>();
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
	D2DManager& d2d = Get<D2DManager>();

	if (statusData.selectedCount > 0 && !statusData.lines.empty())
	{
		const uint32_t selEndIndex{ statusData.selectedBegin + statusData.selectedCount };
		const uint32_t startLine{ status.ConvertToLine(statusData.selectedBegin) };
		const uint32_t endLine{ status.ConvertToLine(selEndIndex) };

		if (startLine == endLine && startLine < statusData.lines.size())
		{
			const uint32_t lastCharIndex{ selEndIndex - 1u };
			const auto [startPos, _] = GetRect(statusData.selectedBegin);
			const auto [__, endPos] = GetRect(lastCharIndex);

			const Vec2 begin{ startPos.x, startPos.y };
			const Vec2 size{ std::max(0.0f, endPos.x - startPos.x), std::max(0.0f, endPos.y - startPos.y) };
			Get<NoteCursor>(objNoteCursor).SetCursor(begin, size);
		}
		else if (startLine < statusData.lines.size())
		{
			const uint32_t lineLen{ static_cast<uint32_t>(statusData.lines[startLine].size()) };
			const uint32_t startCount{ status.ConvertToCount(statusData.selectedBegin) };
			const uint32_t clampedStart{ std::min(startCount, lineLen) };
			const uint32_t selLenInLine{ (lineLen > clampedStart) ? (lineLen - clampedStart) : 0u };

			const NoteTextData& textData = Get<NoteText>(objNoteText).Data();
			const std::string prefixStr{ status.GetLineSubString(startLine, 0, clampedStart) };
			const std::string selectedStr{ status.GetLineSubString(startLine, clampedStart, selLenInLine) };

			const TextMetricsResult metricsFront = d2d.GetMasureText(textData.font, prefixStr, transform.scale);
			const TextMetricsResult metricsInner = d2d.GetMasureText(textData.font, selectedStr, transform.scale);

			const Vec2 begin{ metricsFront.width, static_cast<float>(startLine) * metricsInner.height };
			const Vec2 size{ metricsInner.width, metricsInner.height };
			Get<NoteCursor>(objNoteCursor).SetCursor(begin, size);
		}
		else
		{
			Get<NoteCursor>(objNoteCursor).SetCursor(Vec2::Zero(), Vec2::Zero());
		}
	}
	else
	{
		Get<NoteCursor>(objNoteCursor).SetCursor(Vec2::Zero(), Vec2::Zero());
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