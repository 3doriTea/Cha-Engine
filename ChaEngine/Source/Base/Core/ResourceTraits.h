#pragma once
#include "Resource/ResourceType.h"

namespace cha
{
	/// @brief リソースのデフォルト定義（未定義のタイプ用）
	/// @tparam T リソースの型
	template <ResourceType T> struct ResourceTraits;

	/// @brief 短縮用のリソースデータのエイリアス
	/// @tparam T リソースの型
	template <ResourceType T> using ResourceData_t = typename ResourceTraits<T>::DataT;
	/// @brief 短縮用のリソースレジストリのエイリアス
	/// @tparam T リソースの型
	template <ResourceType T> using ResourceRegistry_t = typename ResourceTraits<T>::RegistryT;
	/// @brief 短縮用のリソース読み込み設定のエイリアス
	/// @tparam T リソースの型
	template <ResourceType T> using ResourceRegistryLoadConfig_t = typename ResourceTraits<T>::LoadConfigT;
}  // namespace cha
