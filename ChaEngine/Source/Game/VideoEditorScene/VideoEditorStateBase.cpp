#include "pch\pch.h"
#include "VideoEditorStateBase.h"
#include "VideoEditorState/VideoEditorStateHome.h"

void VideoEditorStateBase::Start()
{
	Change<VideoEditorStateHome>();
}
