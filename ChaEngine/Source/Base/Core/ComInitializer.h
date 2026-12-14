#pragma once
#include <Base/Base.h>

namespace cha
{
	/// @brief Comを管理するやつ
	class ComInitializer
	{
	public:
		/// @brief コンストラクタ
		ComInitializer() :
			hr_{ CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE) }
		{
		}
		/// @brief デストラクタ
		~ComInitializer()
		{
			if (SUCCEEDED(hr_))
			{
				CoUninitialize();
			}
		}
		/// @brief コピー禁止
		ComInitializer(const ComInitializer&) = delete;
		/// @brief コピー禁止
		ComInitializer& operator=(const ComInitializer&) = delete;

		/// @brief Comの初期化に成功しているか
		/// @return 成功している true / false
		[[nodiscard]] bool Ok() const noexcept { return SUCCEEDED(hr_); }

	private:
		HRESULT hr_;  ///< 結果
	};
}

