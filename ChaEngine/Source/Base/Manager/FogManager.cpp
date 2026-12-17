#include "pch\pch.h"
#include "FogManager.h"
#include "FogManager/FogMaterial.h"

FogManager::FogManager(
    Dx11Manager& _dx11Manager) :
    dx11Manager_{ _dx11Manager }
{
	// 通常の霧を初期設定
	SetConfig(10.0f, 100.0f, Color{ 0.6f, 0.7f, 0.8f });

	// 霧なしマテリアル
	MaterialResource noFogMat{ 8 };
	noFogMat.SetProperty<FogMaterialProperty>();

	FogMaterialProperty* pNoFogProp = static_cast<FogMaterialProperty*>(noFogMat.pProperty.get());

	pNoFogProp->Get().FogMaterial_FogBegin_FogEnd = { 100000.0f, 100001.0f, 0.0f, 0.0f };

	pNoFogProp->Get().FogMaterial_FogColor = { 0.6f, 0.7f, 0.8f };

	noFogMaterial_ = Resource<ResourceType::Material>{ std::move(noFogMat) };
}

void FogManager::Update()
{
	dx11Manager_.SetMaterial(fogMaterial_);
}

void FogManager::Release() {}

void cha::FogManager::SetConfig(
    const float _begin,
    const float _end,
    const Color _color)
{
	MaterialResource mat{ 8 };
	mat.SetProperty<FogMaterialProperty>();

	FogMaterialProperty* pProp = static_cast<FogMaterialProperty*>(mat.pProperty.get());

	pProp->Get().FogMaterial_FogBegin_FogEnd = { _begin, _end, 0.0f, 0.0f };

	pProp->Get().FogMaterial_FogColor = _color;

	fogMaterial_ = Resource<ResourceType::Material>{ std::move(mat) };
}