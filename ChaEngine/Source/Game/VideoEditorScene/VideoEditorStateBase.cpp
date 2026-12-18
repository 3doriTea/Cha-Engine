#include "pch\pch.h"
#include "VideoEditorStateBase.h"
#include "VideoEditorState/VideoEditorStateHome.h"

VideoEditorStateBase::VideoEditorStateBase(const GameObject _objVideoEditorGUI) :
	ObjectBase<VideoEditorStateBaseData>{ _objVideoEditorGUI }
{
}

void VideoEditorStateBase::Start()
{
	Change<VideoEditorStateHome>();
}
