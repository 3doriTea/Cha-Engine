#pragma once
#include "../BasePch.h"
#include "IManager.h"

namespace cha
{
	class WinWindowManager;
	class Dx11Manager;

	/// @brief ImGuiを管理するやつ
	class ImGuiManager : public IManager
	{
	  public:
		/// @brief コンストラクタ
		/// @param _winWindow WinWindowManagerの参照ポインタ
		/// @param _dx11Manager Dx11Managerの参照ポインタ
		ImGuiManager(WinWindowManager& _winWindow, Dx11Manager& _dx11Manager);
		/// @brief デストラクタ
		~ImGuiManager();

		/// @brief 初期化処理
		/// @return 初期化に成功 true / false
		bool Initialize();

		/// @brief 新しいImGuiフレーム
		void NewFrame();

		/// @brief ImGuiの部分を手前に描画する
		void Render();

	  private:
		WinWindowManager& winWindow_;  ///< WinWindowManagerの参照ポインタ
		Dx11Manager& dx11Manager_;     ///< Dx11Managerの参照ポインタ
	};
}  // namespace cha
