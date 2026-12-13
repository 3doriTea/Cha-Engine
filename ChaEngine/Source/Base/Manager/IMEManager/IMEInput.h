#pragma once
#include "../WinMessageManager.h"

#include <string>
#include <vector>

namespace cha
{
	/// @brief IME / テキスト入力の管理。WinMessageManagerにハンドラを登録して動作する
	/// @note Begin〜Endの間だけハンドラが登録される。WinMessageManagerより先に破棄すること
	class IMEInput
	{
	public:
		explicit IMEInput(WinMessageManager& _winMessage) : winMessage_{ _winMessage } {}
		~IMEInput() { End(); }

		IMEInput(const IMEInput&) = delete;
		IMEInput& operator=(const IMEInput&) = delete;

		/// @brief テキスト入力を開始する
		/// @param _hWnd 入力を受けるウィンドウ
		/// @param _compPos 変換候補ウィンドウを出すクライアント座標
		void Begin(HWND _hWnd, POINT _compPos = { 0, 0 });

		/// @brief テキスト入力を終了する(変換中の文字列は破棄)
		void End();

		bool IsActive() const { return !registrations_.empty(); }

		/// @brief 変換候補ウィンドウの位置(クライアント座標)
		void SetCompositionPos(int _x, int _y);

		/// @brief 変換中(未確定)の文字列
		const std::wstring& GetComposition() const { return composition_; }

		/// @brief 確定済みの文字列
		const std::wstring& GetText() const { return text_; }

		void ClearText() { text_.clear(); }

	private:
		std::optional<LRESULT> OnChar(WPARAM _wParam);
		std::optional<LRESULT> OnComposition(HWND _hWnd, LPARAM _lParam);
		void ApplyCompositionPos(HWND _hWnd) const;

	private:
		WinMessageManager& winMessage_;
		std::vector<WinMessageManager::Registration> registrations_;

		HWND hWnd_ = nullptr;
		POINT compPos_{ 0, 0 };
		std::wstring composition_;
		std::wstring text_;
	};
}