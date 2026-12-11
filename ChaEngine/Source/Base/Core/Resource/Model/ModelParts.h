#pragma once
#include "../../../BasePch.h"
#include "../../Resource.h"
#include "../Surface.h"
#include "../Material.h"
#include "ModelMaterial.h"
#include "ModelTransformMaterialProperty.h"

namespace cha
{
	template <ResourceType ResourceTypeV> class Resource;

	/// @brief モデルのパーツ
	struct ModelParts
	{
		Resource<ResourceType::Surface> mesh{};             ///< メッシュ
		Resource<ResourceType::Material> material{};        ///< マテリアル
		Resource<ResourceType::Material> transformMaterial  ///< 座標系マテリアル
		    { MaterialResource::InstanceEmpty<ModelTransformMaterialProperty>() };
		std::string_view name{};  ///< パーツの名前
	};
}  // namespace cha
