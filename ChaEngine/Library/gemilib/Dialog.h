#pragma once

#define NOMINMAX
#include <windows.h>
#include <shobjidl.h>   // IFileOpenDialog, IFileSaveDialog, IShellItemArray
#include <wrl/client.h> // Microsoft::WRL::ComPtr

#include "UTF8.h"

#include <algorithm>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

#include <Base/ManagerRegistry.h>
#include <Base/Manager/WinWindowManager.h>

namespace fs = std::filesystem;
using Microsoft::WRL::ComPtr;

/// @brief Gemini AI が生成したコード群
namespace gemilib
{
	/// @brief ファイル種別フィルタの1項目（UTF-8 / char 想定）
	struct FileTypeFilter
	{
		std::string description; // 例: "テキスト ファイル (*.txt)"
		std::string pattern;     // 例: "*.txt"
	};

	/// @brief 保存ダイアログの設定構造体
	struct SaveDialogConfig
	{
		/// @brief ダイアログのタイトル（空文字なら Windows 既定）
		std::string title{};

		/// @brief 初期表示するディレクトリや初期パス
		/// @details 例: "C:\\Users\\Name\\Documents" または "C:\\Users\\Name\\Documents\\memo.txt"
		std::string initialPath{};

		/// @brief 初期表示するファイル名（例: "untitled.txt"）
		std::string defaultFileName{ "untitled.txt" };

		/// @brief 手動入力時に自動付与する既定の拡張子（先頭の '.' は不要、例: "txt"）
		std::string defaultExtension{ "txt" };

		/// @brief 選択可能なファイル種別フィルタ一覧
		std::vector<FileTypeFilter> filters{
			{ "テキスト ファイル (*.txt)", "*.txt" },
			{ "すべてのファイル (*.*)", "*.*" },
		};

		/// @brief 初期選択するフィルタの 1 始まりインデックス（1以上）
		unsigned int initialFilterIndex{ 1 };

		/// @brief 上書き確認を表示するか
		bool overwritePrompt{ true };

		/// @brief ファイルシステム上のアイテムのみに制限するか
		bool forceFilesystem{ true };

		/// @brief フィルタ拡張子に厳格一致させるか
		bool strictFileTypes{ false };
	};

	/// @brief ファイルを開くダイアログの設定構造体
	struct OpenDialogConfig
	{
		/// @brief ダイアログのタイトル（空文字なら Windows 既定）
		std::string title{};

		/// @brief 初期表示するディレクトリや初期パス
		/// @details 例: "C:\\Users\\Name\\Documents" または "C:\\Users\\Name\\Documents\\memo.txt"
		std::string initialPath{};

		/// @brief 初期表示するファイル名（例: "memo.txt"）
		std::string defaultFileName{};

		/// @brief 拡張子省略時やフィルタ未一致時に補完する既定の拡張子（先頭の '.' は不要、例: "txt"）
		std::string defaultExtension{ "txt" };

		/// @brief 選択可能なファイル種別フィルタ一覧
		std::vector<FileTypeFilter> filters{
			{ "テキスト ファイル (*.txt)", "*.txt" },
			{ "すべてのファイル (*.*)", "*.*" },
		};

		/// @brief 初期選択するフィルタの 1 始まりインデックス（1以上）
		unsigned int initialFilterIndex{ 1 };

		/// @brief 複数ファイルの選択を許可するか
		bool allowMultiselect{ false };

		/// @brief 存在するファイルのみ選択可能にするか
		bool fileMustExist{ true };

		/// @brief 存在するパスのみ選択可能にするか
		bool pathMustExist{ true };

		/// @brief ファイルシステム上のアイテムのみに制限するか
		bool forceFilesystem{ true };

		/// @brief フィルタ拡張子に厳格一致させるか
		bool strictFileTypes{ false };
	};

	namespace detail
	{
		inline std::optional<fs::path> Utf8ToFsPath(const std::string_view _utf8Path)
		{
			if (_utf8Path.empty())
			{
				return std::nullopt;
			}
			std::wstring wide = UTF8ToWide(_utf8Path);
			if (wide.empty())
			{
				return std::nullopt;
			}
			return fs::path{ std::move(wide) };
		}

		inline void ApplyInitialPath(IFileOpenDialog* _dialog, const OpenDialogConfig& _config)
		{
			if (_config.initialPath.empty() || _dialog == nullptr)
			{
				return;
			}

			const auto initPath = Utf8ToFsPath(_config.initialPath);
			if (!initPath.has_value())
			{
				return;
			}

			std::error_code ec{};
			const bool isDir = fs::is_directory(*initPath, ec);

			const fs::path targetDir = isDir ? *initPath : initPath->parent_path();
			if (!targetDir.empty())
			{
				ComPtr<IShellItem> folderItem;
				if (SUCCEEDED(::SHCreateItemFromParsingName(
					targetDir.wstring().c_str(),
					nullptr,
					IID_PPV_ARGS(&folderItem))))
				{
					_dialog->SetFolder(folderItem.Get());
				}
			}

			if (!isDir && initPath->has_filename())
			{
				_dialog->SetFileName(initPath->filename().wstring().c_str());
			}
		}

		inline void ApplyInitialPath(IFileSaveDialog* _dialog, const SaveDialogConfig& _config)
		{
			if (_config.initialPath.empty() || _dialog == nullptr)
			{
				return;
			}

			const auto initPath = Utf8ToFsPath(_config.initialPath);
			if (!initPath.has_value())
			{
				return;
			}

			std::error_code ec{};
			const bool isDir = fs::is_directory(*initPath, ec);

			const fs::path targetDir = isDir ? *initPath : initPath->parent_path();
			if (!targetDir.empty())
			{
				ComPtr<IShellItem> folderItem;
				if (SUCCEEDED(::SHCreateItemFromParsingName(
					targetDir.wstring().c_str(),
					nullptr,
					IID_PPV_ARGS(&folderItem))))
				{
					_dialog->SetFolder(folderItem.Get());
				}
			}

			if (!isDir && initPath->has_filename())
			{
				_dialog->SetFileName(initPath->filename().wstring().c_str());
			}
		}
	} // namespace detail

	/// @brief ファイルを開くダイアログを表示し、選択されたパス一覧(std::vector<fs::path>)を返す
	/// @details キャンセルまたは失敗時は空の vector を返す。COM 初期化済みのスレッドで呼び出すこと。
	[[nodiscard]] inline std::vector<fs::path> ShowOpenFileDialog(const OpenDialogConfig& _config = {})
	{
		HWND owner = ManagerRegistry::Ref< WinWindowManager>().GetWndHandle();

		ComPtr<IFileOpenDialog> dialog;
		if (FAILED(::CoCreateInstance(
			CLSID_FileOpenDialog,
			nullptr,
			CLSCTX_INPROC_SERVER,
			IID_PPV_ARGS(&dialog))))
		{
			return {};
		}

		if (!_config.title.empty())
		{
			const std::wstring wideTitle = UTF8ToWide(_config.title);
			if (!wideTitle.empty())
			{
				dialog->SetTitle(wideTitle.c_str());
			}
		}

		if (!_config.defaultFileName.empty())
		{
			const std::wstring wideDefaultName = UTF8ToWide(_config.defaultFileName);
			if (!wideDefaultName.empty())
			{
				dialog->SetFileName(wideDefaultName.c_str());
			}
		}

		detail::ApplyInitialPath(dialog.Get(), _config);

		if (!_config.defaultExtension.empty())
		{
			std::string_view ext{ _config.defaultExtension };
			if (ext.front() == '.')
			{
				ext.remove_prefix(1);
			}
			if (!ext.empty())
			{
				const std::wstring wideExt = UTF8ToWide(ext);
				if (!wideExt.empty())
				{
					dialog->SetDefaultExtension(wideExt.c_str());
				}
			}
		}

		if (!_config.filters.empty())
		{
			std::vector<std::wstring> wideDescriptions{};
			std::vector<std::wstring> widePatterns{};
			std::vector<COMDLG_FILTERSPEC> filterSpecs{};

			wideDescriptions.reserve(_config.filters.size());
			widePatterns.reserve(_config.filters.size());
			filterSpecs.reserve(_config.filters.size());

			for (const auto& filter : _config.filters)
			{
				std::wstring desc = UTF8ToWide(filter.description);
				std::wstring pat = UTF8ToWide(filter.pattern);
				if (desc.empty() || pat.empty())
				{
					return {};
				}
				wideDescriptions.push_back(std::move(desc));
				widePatterns.push_back(std::move(pat));
				filterSpecs.push_back(COMDLG_FILTERSPEC{
					wideDescriptions.back().c_str(),
					widePatterns.back().c_str()
					});
			}

			if (FAILED(dialog->SetFileTypes(
				static_cast<UINT>(filterSpecs.size()),
				filterSpecs.data())))
			{
				return {};
			}

			const unsigned int clampedIndex = std::clamp(
				_config.initialFilterIndex,
				1u,
				static_cast<unsigned int>(filterSpecs.size()));
			dialog->SetFileTypeIndex(clampedIndex);
		}

		DWORD options = 0;
		if (SUCCEEDED(dialog->GetOptions(&options)))
		{
			if (_config.allowMultiselect)
			{
				options |= FOS_ALLOWMULTISELECT;
			}
			else
			{
				options &= ~FOS_ALLOWMULTISELECT;
			}

			if (_config.fileMustExist)
			{
				options |= FOS_FILEMUSTEXIST;
			}
			else
			{
				options &= ~FOS_FILEMUSTEXIST;
			}

			if (_config.pathMustExist)
			{
				options |= FOS_PATHMUSTEXIST;
			}
			else
			{
				options &= ~FOS_PATHMUSTEXIST;
			}

			if (_config.forceFilesystem)
			{
				options |= FOS_FORCEFILESYSTEM;
			}
			else
			{
				options &= ~FOS_FORCEFILESYSTEM;
			}

			if (_config.strictFileTypes)
			{
				options |= FOS_STRICTFILETYPES;
			}
			else
			{
				options &= ~FOS_STRICTFILETYPES;
			}

			dialog->SetOptions(options);
		}

		if (FAILED(dialog->Show(owner)))
		{
			return {};
		}

		ComPtr<IShellItemArray> results;
		if (FAILED(dialog->GetResults(&results)) || results == nullptr)
		{
			return {};
		}

		DWORD itemCount = 0;
		if (FAILED(results->GetCount(&itemCount)))
		{
			return {};
		}

		std::vector<fs::path> selectedPaths{};
		selectedPaths.reserve(static_cast<size_t>(itemCount));

		for (DWORD i = 0; i < itemCount; ++i)
		{
			ComPtr<IShellItem> item;
			if (FAILED(results->GetItemAt(i, &item)) || item == nullptr)
			{
				continue;
			}

			PWSTR rawPath = nullptr;
			if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &rawPath)) && rawPath != nullptr)
			{
				selectedPaths.emplace_back(rawPath);
				::CoTaskMemFree(rawPath);
			}
		}

		return selectedPaths;
	}

	/// @brief 保存ダイアログを表示し、選択された保存先パス(fs::path)を返す
	/// @details キャンセルまたは失敗時は std::nullopt。COM 初期化済みのスレッドで呼び出すこと。
	[[nodiscard]] inline std::optional<fs::path> ShowSaveFileDialog(const SaveDialogConfig& _config = {})
	{
		HWND owner = ManagerRegistry::Ref< WinWindowManager>().GetWndHandle();

		ComPtr<IFileSaveDialog> dialog;
		if (FAILED(::CoCreateInstance(
			CLSID_FileSaveDialog,
			nullptr,
			CLSCTX_INPROC_SERVER,
			IID_PPV_ARGS(&dialog))))
		{
			return std::nullopt;
		}

		if (!_config.title.empty())
		{
			const std::wstring wideTitle = UTF8ToWide(_config.title);
			if (!wideTitle.empty())
			{
				dialog->SetTitle(wideTitle.c_str());
			}
		}

		if (!_config.defaultFileName.empty())
		{
			const std::wstring wideDefaultName = UTF8ToWide(_config.defaultFileName);
			if (!wideDefaultName.empty())
			{
				dialog->SetFileName(wideDefaultName.c_str());
			}
		}

		detail::ApplyInitialPath(dialog.Get(), _config);

		if (!_config.defaultExtension.empty())
		{
			std::string_view ext{ _config.defaultExtension };
			if (ext.front() == '.')
			{
				ext.remove_prefix(1);
			}
			if (!ext.empty())
			{
				const std::wstring wideExt = UTF8ToWide(ext);
				if (!wideExt.empty())
				{
					dialog->SetDefaultExtension(wideExt.c_str());
				}
			}
		}

		if (!_config.filters.empty())
		{
			std::vector<std::wstring> wideDescriptions{};
			std::vector<std::wstring> widePatterns{};
			std::vector<COMDLG_FILTERSPEC> filterSpecs{};

			wideDescriptions.reserve(_config.filters.size());
			widePatterns.reserve(_config.filters.size());
			filterSpecs.reserve(_config.filters.size());

			for (const auto& filter : _config.filters)
			{
				std::wstring desc = UTF8ToWide(filter.description);
				std::wstring pat = UTF8ToWide(filter.pattern);
				if (desc.empty() || pat.empty())
				{
					return std::nullopt;
				}
				wideDescriptions.push_back(std::move(desc));
				widePatterns.push_back(std::move(pat));
				filterSpecs.push_back(COMDLG_FILTERSPEC{
					wideDescriptions.back().c_str(),
					widePatterns.back().c_str()
					});
			}

			if (FAILED(dialog->SetFileTypes(
				static_cast<UINT>(filterSpecs.size()),
				filterSpecs.data())))
			{
				return std::nullopt;
			}

			const unsigned int clampedIndex = std::clamp(
				_config.initialFilterIndex,
				1u,
				static_cast<unsigned int>(filterSpecs.size()));
			dialog->SetFileTypeIndex(clampedIndex);
		}

		DWORD options = 0;
		if (SUCCEEDED(dialog->GetOptions(&options)))
		{
			if (_config.forceFilesystem)
			{
				options |= FOS_FORCEFILESYSTEM;
			}
			else
			{
				options &= ~FOS_FORCEFILESYSTEM;
			}

			if (_config.overwritePrompt)
			{
				options |= FOS_OVERWRITEPROMPT;
			}
			else
			{
				options &= ~FOS_OVERWRITEPROMPT;
			}

			if (_config.strictFileTypes)
			{
				options |= FOS_STRICTFILETYPES;
			}
			else
			{
				options &= ~FOS_STRICTFILETYPES;
			}

			dialog->SetOptions(options);
		}

		if (FAILED(dialog->Show(owner)))
		{
			return std::nullopt;
		}

		ComPtr<IShellItem> resultItem;
		if (FAILED(dialog->GetResult(&resultItem)))
		{
			return std::nullopt;
		}

		PWSTR rawPath = nullptr;
		if (FAILED(resultItem->GetDisplayName(SIGDN_FILESYSPATH, &rawPath)))
		{
			return std::nullopt;
		}

		fs::path selectedPath{ rawPath };
		::CoTaskMemFree(rawPath);
		return selectedPath;
	}
} // namespace gemilib