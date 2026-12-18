#pragma once
#include <Game/Game.h>
#include "IVideoEditorState.h"


#define VIDEOEDITORSTATEBASE_HEAD using VideoEditorStateBase::VideoEditorStateBase; \
friend class GameObjectCollection;

struct VideoEditorStateBaseData
{
	VideoEditorStateBaseData(const GameObject _objVideoEditorGUI) :
		objVideoEditorGUI{ _objVideoEditorGUI }
	{
	}

	GameObject objVideoEditorGUI{};
};

class VideoEditorStateBase : public ObjectBase<VideoEditorStateBaseData>, IVideoEditorState
{
public:
	VideoEditorStateBase(const GameObject _objVideoEditorGUI);
	virtual ~VideoEditorStateBase() = default;

	/// @brief 開始処理
	void Start() override;

	virtual void UpdateGUI() override = 0;

	template<typename T>
	void Change()
	{
		objVideoEditorGUI = GetScene().Instantiate<T>(objVideoEditorGUI);
	}
};
