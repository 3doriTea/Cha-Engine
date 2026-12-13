#include "pch\pch.h"
#include "ClipboardSystem.h"
#include <gemilib/UTF8.h>
#include <Base/Manager/WinWindowManager.h>

bool ClipboardSystem::SetClipboardUTF8(const std::string_view _content)
{
	const std::wstring wide = gemilib::UTF8ToWide(_content);
	if (wide.empty())
	{
		return false;
	}

	HWND hWnd = ManagerRegistry::Ref<WinWindowManager>().GetWndHandle();
	if (!OpenClipboard(hWnd))
	{
		return false;
	}

	if (!EmptyClipboard())
	{
		CloseClipboard();
		return false;
	}

	const std::size_t byteSize = (wide.size() + 1) * sizeof(wchar_t);
	HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, byteSize);
	if (!hMem)
	{
		CloseClipboard();
		return false;
	}

	void* pDst = GlobalLock(hMem);
	if (!pDst)
	{
		GlobalFree(hMem);
		CloseClipboard();
		return false;
	}

	std::memcpy(pDst, wide.data(), wide.size() * sizeof(wchar_t));
	static_cast<wchar_t*>(pDst)[wide.size()] = L'\0';
	GlobalUnlock(hMem);

	if (!SetClipboardData(CF_UNICODETEXT, hMem))
	{
		GlobalFree(hMem);
		CloseClipboard();
		return false;
	}

	CloseClipboard();
	return true;
}

std::string ClipboardSystem::GetClipboardUTF8()
{
	if (!IsClipboardFormatAvailable(CF_UNICODETEXT))
	{
		return {};
	}

	HWND hWnd = ManagerRegistry::Ref<WinWindowManager>().GetWndHandle();
	if (!OpenClipboard(hWnd))
	{
		return {};
	}

	HANDLE hData = GetClipboardData(CF_UNICODETEXT);
	if (!hData)
	{
		CloseClipboard();
		return {};
	}

	const wchar_t* pText = static_cast<const wchar_t*>(GlobalLock(hData));
	if (!pText)
	{
		CloseClipboard();
		return {};
	}

	std::string utf8 = gemilib::WideToUTF8(std::wstring_view{ pText });
	GlobalUnlock(hData);
	CloseClipboard();

	// クリップボード内の CRLF (\r\n) をエディタ基準の \n に揃える場合
	utf8.erase(std::remove(utf8.begin(), utf8.end(), '\r'), utf8.end());
	return utf8;
}
