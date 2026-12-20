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

	if ((cameraNearClipDistance - cameraFarClipDistance) * (cameraNearClipDistance - cameraFarClipDistance) <= FLT_EPSILON)
	{
		return false;
	}

	dx11Manager_.ClearResources();

	auto& depthRes = textureReflDepth.Get();
	assert(depthRes.pDSV != nullptr && "textureReflDepth の DSV が未作成");
	assert(depthRes.imageSize == textureRefl.Get().imageSize && "RT と深度のサイズ不一致");

	isReflectionRenderering_ = true;

	const float h = height;

	// 1. カメラ位置を y = h で鏡面反射
	const XMVECTOR reflCamPos = XMVectorSet(
		cameraPosition.x,
		2.0f * h - cameraPosition.y,
		cameraPosition.z,
		1.0f);

	// 2. 既存の View 行列からカメラのワールド基底を取り出し、ローカル X 軸を反転
	XMMATRIX reflCamWorld = XMMatrixInverse(nullptr, cameraViewMatrix);
	reflCamWorld.r[0] = XMVectorNegate(reflCamWorld.r[0]);

	// 平面 y = h に対する Y 成分の鏡面反射も合わせる場合
	const XMVECTOR mirrorY = XMVectorSet(1.0f, -1.0f, 1.0f, 0.0f);
	reflCamWorld.r[1] = XMVector3Normalize(XMVectorMultiply(reflCamWorld.r[1], mirrorY));
	reflCamWorld.r[2] = XMVector3Normalize(XMVectorMultiply(reflCamWorld.r[2], mirrorY));
	reflCamWorld.r[3] = reflCamPos;

	// 3. View 行列へ戻す
	const XMMATRIX reflView = XMMatrixInverse(nullptr, reflCamWorld);

	const Vec2 imageSize = textureRefl.Get().imageSize;
	const XMMATRIX projMatrix = XMMatrixPerspectiveFovLH(
		cameraFOV,
		imageSize.x / imageSize.y,
		cameraNearClipDistance,
		cameraFarClipDistance);

	const Mat4x4 reflCameraViewProj = XMMatrixMultiply(
		XMMatrixMultiply(reflView, projMatrix),
		XMMatrixScaling(-1.0f, 1.0f, 1.0f));

	MaterialResource& material = cameraMaterial.Get();
	auto* pCameraMaterialProperty = static_cast<CameraMaterialProperty*>(material.pProperty.get());
	(*pCameraMaterialProperty)->viewProjectionMatrix = reflCameraViewProj;
	(*pCameraMaterialProperty)->position = {
		cameraPosition.x,
		2.0f * h - cameraPosition.y,
		cameraPosition.z
	};

	dx11Manager_.SetMaterial(cameraMaterial);

	// 反射マテリアル送信
	auto* pMat = static_cast<ReflMaterialProperty*>(materialRefl.Get().pProperty.get());
	pMat->Get().ReflMaterial_IsRender_Level = { 1.0f, height, 0.0f, 0.0f };
	dx11Manager_.SetMaterial(materialRefl);
	dx11Manager_.SetRenderTarget(textureRefl, textureReflDepth);
	dx11Manager_.ClearRenderTarget(textureRefl, Color::CLEAR, textureReflDepth);

	

	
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
