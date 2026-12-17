#pragma once
#include <Game/Game.h>

namespace cha
{
	class Dx11Manager;

	/// @brief 霧マネージャー
	class FogManager : public IManager
	{
	  public:
		FogManager(Dx11Manager& _dx11Manager);

		/// @brief 更新処理
		void Update();

		/// @brief 解放処理
		void Release() override;

		/// @brief 霧を設定する
		/// @param _begin 霧の開始距離
		/// @param _end 霧の終了距離
		/// @param _color 霧の色
		void SetConfig(const float _begin, const float _end, const Color _color = { 0.6f, 0.7f, 0.8f });

	  private:
		Resource<Material> fogMaterial_{};
		Resource<Material> noFogMaterial_{};

		Dx11Manager& dx11Manager_;

		bool isEnabled_{ true };
	};
}  // namespace cha