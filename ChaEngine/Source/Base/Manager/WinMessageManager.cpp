#include "WinMessageManager.h"
#include "../../resource.h"
#include <imgui/imgui_impl_dx11.h>

#include <algorithm>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

extern LRESULT CursorRawInputHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

cha::WinMessageManager::WinMessageManager(const HINSTANCE _hInstance) :
	INSTANCE_HANDLE_{ _hInstance }
{
	s_instance_ = this;
}

cha::WinMessageManager::~WinMessageManager()
{
	if (s_instance_ == this)
	{
		s_instance_ = nullptr;
	}
}

bool cha::WinMessageManager::Update()
{
	MSG msg{};
	while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
	{
		if (msg.message == WM_QUIT)
		{
			return false; // アプリ終了
		}
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return true;
}

cha::WinMessageManager::Registration cha::WinMessageManager::AddHandler(UINT _message, Handler _handler, int _priority)
{
	const HandlerId id = nextId_++;
	Entry entry{ id, _priority, std::move(_handler) };

	if (dispatchDepth_ > 0)
	{
		// ディスパッチ中にvectorを変更すると反復が壊れるので後回しにする
		pendingAdds_.emplace_back(_message, std::move(entry));
	}
	else
	{
		InsertSorted(_message, std::move(entry));
	}
	return Registration{ this, id };
}

void cha::WinMessageManager::RemoveHandler(HandlerId _id)
{
	if (_id == INVALID_HANDLER_ID) return;

	// まだ反映されていない追加分
	std::erase_if(pendingAdds_, [_id](const auto& _p) { return _p.second.id == _id; });

	for (auto& [message, list] : handlers_)
	{
		if (dispatchDepth_ > 0)
		{
			// ハンドラ自身が解除を呼ぶ場合もあるので、実行中は印だけ付ける
			for (auto& e : list)
			{
				if (e.id == _id)
				{
					e.removed = true;
					needsCleanup_ = true;
				}
			}
		}
		else
		{
			std::erase_if(list, [_id](const Entry& _e) { return _e.id == _id; });
		}
	}
}

void cha::WinMessageManager::InsertSorted(UINT _message, Entry&& _entry)
{
	auto& list = handlers_[_message];
	// 優先度の高い順、同順位は登録順
	const auto pos = std::find_if(list.begin(), list.end(),
		[&](const Entry& _e) { return _e.priority < _entry.priority; });
	list.insert(pos, std::move(_entry));
}

void cha::WinMessageManager::FlushPending()
{
	if (needsCleanup_)
	{
		for (auto& [message, list] : handlers_)
		{
			std::erase_if(list, [](const Entry& _e) { return _e.removed; });
		}
		needsCleanup_ = false;
	}

	if (!pendingAdds_.empty())
	{
		auto adds = std::move(pendingAdds_);
		pendingAdds_.clear();
		for (auto& [message, entry] : adds)
		{
			InsertSorted(message, std::move(entry));
		}
	}
}

std::optional<LRESULT> cha::WinMessageManager::Dispatch(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	const auto it = handlers_.find(message);
	if (it == handlers_.end())
	{
		return std::nullopt;
	}

	std::optional<LRESULT> result;
	auto& list = it->second;

	++dispatchDepth_;
	for (std::size_t i = 0; i < list.size(); ++i)
	{
		if (list[i].removed) continue;

		result = list[i].handler(hWnd, message, wParam, lParam);
		if (result.has_value()) break;
	}
	if (--dispatchDepth_ == 0)
	{
		FlushPending();
	}

	return result;
}

LRESULT CALLBACK cha::WinMessageManager::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	if (s_instance_)
	{
		return s_instance_->HandleMessage(hWnd, message, wParam, lParam);
	}
	return DefWindowProc(hWnd, message, wParam, lParam);
}

LRESULT cha::WinMessageManager::HandleMessage(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	// 登録されたハンドラ(IMESystemなど)を最優先
	if (const auto handled = Dispatch(hWnd, message, wParam, lParam))
	{
		return *handled;
	}

	if (ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam))
	{
		return true;
	}

	if (const LRESULT lResult = CursorRawInputHandler(hWnd, message, wParam, lParam))
	{
		return lResult;
	}

	switch (message)
	{
	case WM_DESTROY:
		// 終了時は確実にカーソルを戻す
		ClipCursor(nullptr);
		while (ShowCursor(TRUE) < 0);
		PostQuitMessage(0);
		return 0;

	default:
		return DefWindowProc(hWnd, message, wParam, lParam);
	}
}