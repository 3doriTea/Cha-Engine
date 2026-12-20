#pragma once
#include <Game/Game.h>
#include "IVideoEditorState.h"
#include "VideoEditorGUI.h"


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

class VideoEditorStateBase : public ObjectBase<VideoEditorStateBaseData>, public IVideoEditorState
{
public:
	VideoEditorStateBase(const GameObject _objVideoEditorGUI);
	virtual ~VideoEditorStateBase() = default;

	/// @brief メインパネルはデフォルトで隠さない
	/// @return 
	virtual bool IsHideMainPanel() const override { return false; }

	/// @brief 開始処理
	void Start() override;

	virtual void UpdateGUI() override = 0;

	template<typename T, typename ...Args>
	void Change(Args&& ..._args)
	{
		GameObject objVideoEditorState = GetScene().Instantiate<T>(objVideoEditorGUI);
		Get<VideoEditorGUI>(objVideoEditorGUI).Data().objVideoEditorState = objVideoEditorState;
		Get<T>(objVideoEditorState).StartGUI(std::forward<Args>(_args)...);
	}
};
