#include "pch\pch.h"
#include "NoteCursorVertical.h"

void NoteCursorVertical::SetCursor(const Vec2 _begin, const Vec2 _size)
{
	transform.position = _begin;
	transform.scale = { 3.0f, _size.y };
}

void NoteCursorVertical::Update()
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

