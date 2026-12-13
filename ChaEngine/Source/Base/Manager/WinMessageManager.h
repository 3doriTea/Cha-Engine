#pragma once
#include "IManager.h"

#include <cstdint>
#include <functional>
#include <optional>
#include <unordered_map>
#include <utility>
#include <vector>

namespace cha
{
	/// @brief Window メッセージ
	class WinMessageManager : public IManager
	{
	public:
		using HandlerId = std::uint32_t;
		static constexpr HandlerId INVALID_HANDLER_ID = 0;

		/// @brief メッセージハンドラ
		/// @return std::nullopt: 未処理(次のハンドラへ) / 値あり: 処理済み。WndProcはその値を返す
		using Handler = std::function<std::optional<LRESULT>(HWND, UINT, WPARAM, LPARAM)>;

		/// @brief 登録の寿命を管理するハンドル。破棄(Reset)すると自動で登録解除される
		/// @note WinMessageManagerより長生きさせないこと
		class [[nodiscard]] Registration
		{
		public:
			Registration() = default;
			Registration(WinMessageManager* _manager, HandlerId _id) : manager_{ _manager }, id_{ _id } {}
			Registration(const Registration&) = delete;
			Registration& operator=(const Registration&) = delete;
			Registration(Registration&& _other) noexcept
				: manager_{ std::exchange(_other.manager_, nullptr) }
				, id_{ std::exchange(_other.id_, INVALID_HANDLER_ID) }
			{
			}
			Registration& operator=(Registration&& _other) noexcept
			{
				if (this != &_other)
				{
					Reset();
					manager_ = std::exchange(_other.manager_, nullptr);
					id_ = std::exchange(_other.id_, INVALID_HANDLER_ID);
				}
				return *this;
			}
			~Registration() { Reset(); }

			void Reset()
			{
				if (manager_)
				{
					manager_->RemoveHandler(id_);
					manager_ = nullptr;
					id_ = INVALID_HANDLER_ID;
				}
			}

			explicit operator bool() const { return manager_ != nullptr; }

		private:
			WinMessageManager* manager_ = nullptr;
			HandlerId id_ = INVALID_HANDLER_ID;
		};

	public:
		WinMessageManager(const HINSTANCE _hInstance);
		~WinMessageManager();

		WinMessageManager(const WinMessageManager&) = delete;
		WinMessageManager& operator=(const WinMessageManager&) = delete;

		bool Update();

		/// @brief WndProc関数を取得
		/// @return WndProc関数ポインタ
		WNDPROC GetWndProc() const { return WndProc; }

		/// @brief 特定メッセージのハンドラを登録する
		/// @param _message WM_xxx
		/// @param _handler 未処理ならstd::nulloptを返す。処理済みなら戻り値(通常は0)を返す
		/// @param _priority 大きいほど先に呼ばれる(同値なら登録順)。ImGuiより先に呼ばれる
		/// @return 登録ハンドル(保持している間だけ有効)
		[[nodiscard]] Registration AddHandler(UINT _message, Handler _handler, int _priority = 0);

		/// @brief 登録解除(通常はRegistrationの破棄で行われる)
		void RemoveHandler(HandlerId _id);

	private:
		struct Entry
		{
			HandlerId id;
			int priority;
			Handler handler;
			bool removed = false;
		};

		static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

		LRESULT HandleMessage(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
		std::optional<LRESULT> Dispatch(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
		void InsertSorted(UINT _message, Entry&& _entry);
		void FlushPending();

	private:
		const HINSTANCE INSTANCE_HANDLE_;

		std::unordered_map<UINT, std::vector<Entry>> handlers_;
		std::vector<std::pair<UINT, Entry>> pendingAdds_; // ディスパッチ中に追加されたもの
		HandlerId nextId_ = 1;
		int dispatchDepth_ = 0;
		bool needsCleanup_ = false;

		// WndProcはstaticなので、インスタンスへ橋渡しする
		inline static WinMessageManager* s_instance_ = nullptr;
	};
}