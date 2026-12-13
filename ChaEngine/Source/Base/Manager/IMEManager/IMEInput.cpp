#include "IMEInput.h"

#include <imm.h>
#pragma comment(lib, "imm32.lib")

namespace
{
	/// ImmGetContext / ImmReleaseContext のRAII
	class ImmContext
	{
	public:
		explicit ImmContext(HWND _hWnd) : hWnd_{ _hWnd }, hImc_{ ImmGetContext(_hWnd) } {}
		~ImmContext() { if (hImc_) ImmReleaseContext(hWnd_, hImc_); }
		ImmContext(const ImmContext&) = delete;
		ImmContext& operator=(const ImmContext&) = delete;

		HIMC Get() const { return hImc_; }
		explicit operator bool() const { return hImc_ != nullptr; }

	private:
		HWND hWnd_;
		HIMC hImc_;
	};

	std::wstring GetImmString(HIMC _hImc, DWORD _type)
	{
		const LONG bytes = ImmGetCompositionStringW(_hImc, _type, nullptr, 0);
		if (bytes <= 0) return {};

		std::wstring str(static_cast<size_t>(bytes) / sizeof(wchar_t), L'\0');
		ImmGetCompositionStringW(_hImc, _type, str.data(), bytes);
		return str;
	}

	// ImGuiやカーソル処理より先に呼ばれるようにする
	constexpr int HANDLER_PRIORITY = 100;
}

void cha::IMEInput::Begin(HWND _hWnd, POINT _compPos)
{
	if (IsActive()) return;

	hWnd_ = _hWnd;
	compPos_ = _compPos;
	composition_.clear();

	registrations_.push_back(winMessage_.AddHandler(WM_CHAR,
		[this](HWND, UINT, WPARAM _w, LPARAM) { return OnChar(_w); }, HANDLER_PRIORITY));

	registrations_.push_back(winMessage_.AddHandler(WM_IME_COMPOSITION,
		[this](HWND _h, UINT, WPARAM, LPARAM _l) { return OnComposition(_h, _l); }, HANDLER_PRIORITY));

	// 既定の変換ウィンドウを出さない(自前で描画するため)。位置だけ指定しておく
	registrations_.push_back(winMessage_.AddHandler(WM_IME_STARTCOMPOSITION,
		[this](HWND _h, UINT, WPARAM, LPARAM) -> std::optional<LRESULT>
	{
		ApplyCompositionPos(_h);
		return 0;
	}, HANDLER_PRIORITY));

	// キャンセル時などにも未確定文字列が残らないようにする
	registrations_.push_back(winMessage_.AddHandler(WM_IME_ENDCOMPOSITION,
		[this](HWND, UINT, WPARAM, LPARAM) -> std::optional<LRESULT>
	{
		composition_.clear();
		return 0;
	}, HANDLER_PRIORITY));

	ApplyCompositionPos(hWnd_);
}

void cha::IMEInput::End()
{
	if (!IsActive()) return;

	// 変換中なら取り消す
	if (hWnd_)
	{
		if (ImmContext imc{ hWnd_ })
		{
			ImmNotifyIME(imc.Get(), NI_COMPOSITIONSTR, CPS_CANCEL, 0);
		}
	}

	registrations_.clear(); // 登録解除
	composition_.clear();
	hWnd_ = nullptr;
}

void cha::IMEInput::SetCompositionPos(int _x, int _y)
{
	compPos_ = { _x, _y };
	if (hWnd_)
	{
		ApplyCompositionPos(hWnd_);
	}
}

void cha::IMEInput::ApplyCompositionPos(HWND _hWnd) const
{
	if (ImmContext imc{ _hWnd })
	{
		COMPOSITIONFORM form{};
		form.dwStyle = CFS_POINT;
		form.ptCurrentPos = compPos_;
		ImmSetCompositionWindow(imc.Get(), &form);
	}
}

std::optional<LRESULT> cha::IMEInput::OnChar(WPARAM _wParam)
{
	const wchar_t ch = static_cast<wchar_t>(_wParam);

	if (ch == L'\b')
	{
		if (!text_.empty()) text_.pop_back();
	}
	else if (ch >= 32 && ch != 127) // 制御文字とDELは除外
	{
		text_.push_back(ch); // サロゲートペアは2回に分かれて届くが、そのまま連結でよい
	}
	// Enter等の制御文字は文字としては追加しない(必要ならここで拾う)

	return 0;
}

std::optional<LRESULT> cha::IMEInput::OnComposition(HWND _hWnd, LPARAM _lParam)
{
	if (ImmContext imc{ _hWnd })
	{
		if (_lParam & GCS_RESULTSTR)
		{
			text_ += GetImmString(imc.Get(), GCS_RESULTSTR);
			composition_.clear();
		}
		if (_lParam & GCS_COMPSTR)
		{
			composition_ = GetImmString(imc.Get(), GCS_COMPSTR);
		}
		if (_lParam == 0)
		{
			composition_.clear(); // 変換のキャンセル
		}
	}

	// DefWindowProcに流すとWM_IME_CHAR→WM_CHARが生成され、確定文字が二重に入るので必ず処理済みにする
	return 0;
}
