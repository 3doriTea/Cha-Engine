#pragma once
#include <Game/Game.h>
#include "IVideoEditorState.h"

struct VideoEditorStateBaseData
{
	VideoEditorStateBaseData(const GameObject _objVideoEditorGUI) :
		objVideoEditorGUI{ _objVideoEditorGUI }
	{
	}

	GameObject objVideoEditorGUI{};
};

class VideoEditorStateBase : ObjectBase<VideoEditorStateBaseData>, IVideoEditorState
{
public:
	using ObjectBase<VideoEditorStateBaseData>::ObjectBase;
	virtual ~VideoEditorStateBase() = default;

	/// @brief 開始処理
	void Start() override;

	template<typename T>
	void Change()
	{
		objVideoEditorGUI = GetScene().Instantiate<T>();
	}
};
