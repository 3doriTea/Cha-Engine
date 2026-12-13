#include "pch\pch.h"
#include "NoteFrame.h"
#include "NoteCursor.h"
#include "NoteText.h"
#include "NoteStatus.h"
#include "NoteInput.h"

#include <algorithm>

void NoteFrame::Start()
{
	objNoteStatus = GetScene().Instantiate<NoteStatus>();
	objNoteCursor = GetScene().Instantiate<NoteCursor>();
	objNoteText = GetScene().Instantiate<NoteText>();
	objNoteInput = GetScene().Instantiate<NoteInput>(objNoteStatus);

	image.baseColor = Color::WHITE;

	Get<NoteStatus>(objNoteStatus).SetContent("テストテキストTestText\nTestTextテストてきすと");
	Get<NoteText>(objNoteText).SetText(Get<NoteStatus>(objNoteStatus).Data().content);
}

void NoteFrame::Update()
{
	NoteStatus& status = Get<NoteStatus>(objNoteStatus);
	NoteStatusData& statusData = status.Data();
	NoteTextData& textData = Get<NoteText>(objNoteText).Data();
	D2DManager& d2d = Get<D2DManager>();

	if (statusData.selectedCount > 0 && !statusData.lines.empty())
	{
		const uint32_t selEndIndex{ statusData.selectedBegin + statusData.selectedCount };
		const uint32_t startLine{ status.ConvertToLine(statusData.selectedBegin) };
		const uint32_t startCount{ status.ConvertToCount(statusData.selectedBegin) };
		const uint32_t endLine{ status.ConvertToLine(selEndIndex) };
		const uint32_t endCount{ status.ConvertToCount(selEndIndex) };

		if (startLine < statusData.lines.size())
		{
			const uint32_t lineLen{ static_cast<uint32_t>(statusData.lines[startLine].size()) };
			const uint32_t clampedStart{ std::min(startCount, lineLen) };
			const uint32_t clampedEnd{ (startLine == endLine) ? std::min(endCount, lineLen) : lineLen };
			const uint32_t selLenInLine{ (clampedEnd > clampedStart) ? (clampedEnd - clampedStart) : 0u };

			const std::string prefixStr{ status.GetLineSubString(startLine, 0, clampedStart) };
			const std::string selectedStr{ status.GetLineSubString(startLine, clampedStart, selLenInLine) };

			const TextMetricsResult metricsFront = d2d.GetMasureText(textData.font, prefixStr, transform.scale);
			const TextMetricsResult metricsInner = d2d.GetMasureText(textData.font, selectedStr, transform.scale);

			Vec2 begin{ metricsFront.width, static_cast<float>(startLine) * metricsInner.height };
			Vec2 size{ metricsInner.width, metricsInner.height };
			Get<NoteCursor>(objNoteCursor).SetCursor(begin, size);
		}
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