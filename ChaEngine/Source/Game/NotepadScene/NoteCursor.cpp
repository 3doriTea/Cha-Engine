#include "pch\pch.h"
#include "NoteCursor.h"

void NoteCursor::UpdateNote(const TextMetricsResult& _metrics)
{
	transform.scale = { _metrics.width, _metrics.height };
}

void NoteCursor::Start()
{
}

void NoteCursor::Update()
{
	// 点滅処理
	freshTimeLeft -= Get<DeltaTime>();
	if (freshTimeLeft <= 0.0f)
	{
		freshTimeLeft += freshTimeLeftMax;
	}

	if (freshTimeLeft <= frashBlackOutTime)
	{
		image.baseColor = COLOR_HIDE;
	}
	else
	{

		image.baseColor = COLOR_SHOW;
	}
}
