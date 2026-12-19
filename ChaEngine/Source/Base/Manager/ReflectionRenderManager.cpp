#include "pch\pch.h"
#include "ReflectionRenderManager.h"
#include "ReflectionRenderManager/ReflMaterial.h"
#include "Dx11Manager.h"
#include <Game/System/CameraSystem/CameraMaterialProperty.h>

cha::ReflectionRenderManager::ReflectionRenderManager(Dx11Manager& _dx11Manager) :
	dx11Manager_{ _dx11Manager }
{
	// マテリアル作成
	MaterialResource material{ 11 };

	std::unique_ptr<ReflMaterialProperty> pMaterialProperty = std::make_unique<ReflMaterialProperty>();
	material.TryLoad(std::move(pMaterialProperty));
	materialRefl = Resource<ResourceType::Material>{ std::move(material) };

	cameraMaterial = MaterialResource{};
	cameraMaterial.Get().SetProperty<CameraMaterialProperty>();
	cameraMaterial.Get().slot = 1;
}

bool cha::ReflectionRenderManager::BeginRender()
{
	using namespace DirectX;

	dx11Manager_.ClearResources();

	auto& depthRes = textureReflDepth.Get();
	assert(depthRes.pDSV != nullptr && "textureReflDepth の DSV が未作成");
	assert(depthRes.imageSize == textureRefl.Get().imageSize && "RT と深度のサイズ不一致");

	isReflectionRenderering_ = true;

	// 平面 y = seaLevel に対するワールド反射行列（行ベクトル前提）
	XMMATRIX reflWorld = XMMatrixSet(
		1.0f, 0.0f, 0.0f, 0.0f,
		0.0f, -1.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f, 0.0f,
		0.0f, 2.0f * height, 0.0f, 1.0f
	);

	// 既存 View 行列の規約に合わせて合成（転置が必要なエンジンなら適宜 XMMatrixTranspose）
	Mat4x4 reflView = reflWorld * cameraViewMatrix;

	Vec2 imageSize = textureRefl.Get().imageSize;

	Mat4x4 projMatrix = XMMatrixPerspectiveFovLH(
		cameraFOV,
		imageSize.x / imageSize.y,
		cameraNearClipDistance,
		cameraFarClipDistance);
	Mat4x4 reflCameraViewProj = reflView * projMatrix;

	// 反射カメラマテリアル送信
	auto* pMat = static_cast<ReflMaterialProperty*>(materialRefl.Get().pProperty.get());
	pMat->Get().ReflMaterial_IsRender_Level = { 1.0f, height, 0.0f, 0.0f };
	dx11Manager_.SetMaterial(materialRefl);
	dx11Manager_.SetRenderTarget(textureRefl, textureReflDepth);
	dx11Manager_.ClearRenderTarget(textureRefl, Color::CLEAR, textureReflDepth);

	

	MaterialResource& material = cameraMaterial.Get();

	CameraMaterialProperty* pCameraMaterialProperty = static_cast<CameraMaterialProperty*>(material.pProperty.get());

	(*pCameraMaterialProperty)->viewProjectionMatrix = reflCameraViewProj;
	(*pCameraMaterialProperty)->position = { cameraPosition.x, 2.0f * height - cameraPosition.y, cameraPosition.z };

	dx11Manager_.SetMaterial(cameraMaterial);
	return true;
}

bool cha::ReflectionRenderManager::EndRender()
{
	// 反射カメラマテリアル送信
	auto* pMat = static_cast<ReflMaterialProperty*>(materialRefl.Get().pProperty.get());
	pMat->Get().ReflMaterial_IsRender_Level = { 0.0f, height, 0.0f, 0.0f };
	dx11Manager_.SetMaterial(materialRefl);

	dx11Manager_.ResetRenderTargets();

	isReflectionRenderering_ = false;

	return true;
}
