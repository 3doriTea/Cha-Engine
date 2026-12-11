#include "pch\pch.h"
#include "NoteFrame.h"
#include "NoteCursor.h"

void NoteFrame::Start()
{
	objNoteCursor = GetScene().Instantiate<NoteCursor>();

	image.baseColor = Color::WHITE;
	text.content = "テストテキストTestText\nTestTextテストてきすと";
}

void NoteFrame::Update()
{
	TextMetricsResult matrics = Get<D2DManager>().GetMasureText(font, text.content, transform.scale);
	Get<NoteCursor>(objNoteCursor).UpdateNote(matrics);
}
