#include "pch\pch.h"
#include "Sea.h"
#include "Sea/SeaMaterial.h"
#include "Sea/SeaCameraMaterial.h"
#include <Base/Manager/ReflectionRenderManager.h>

void Sea::Start()
{
	surfacePlane.SetResolution(resolution);
	surfacePlane.SetScale(planeScale);
	surfacePlane.SetHeight(height);
	surfacePlane.Regenerate();

	Dx11Manager& dx11 = Get<Dx11Manager>();
	dx11.ClearRenderTarget(textureWaveInput, Color::BLACK);
	dx11.ClearRenderTarget(textureWavePrev, Color::BLACK);
	dx11.ClearRenderTarget(textureWavePrevPrev, Color::BLACK);
	dx11.ClearRenderTarget(textureWaveOut, Color::BLACK);

	{  // マテリアル作成
		MaterialResource material{ 7 };

		std::unique_ptr<SeaMaterialProperty> pMaterialProperty = std::make_unique<SeaMaterialProperty>();
		material.TryLoad(std::move(pMaterialProperty));
		this->materialSource = Resource<ResourceType::Material>{ std::move(material) };
	}
	{  // マテリアル作成
		MaterialResource material{ 9 };

		std::unique_ptr<SeaCameraMaterialProperty> pMaterialProperty = std::make_unique<SeaCameraMaterialProperty>();
		material.TryLoad(std::move(pMaterialProperty));
		this->materialCamera = Resource<ResourceType::Material>{ std::move(material) };
	}
}

void Sea::Update()
{
	if (Get<InputSystem>().GetKey(KeyCode::G))
	{
		AddWaveSource({ .position = { 50.0f, height, 50.0f }, .radius = 5.0f, .velocity = 1.0f });
	}

	CameraSystemData& cameraSystemData = Get<CameraSystem>().Data();
	const Vec3 cameraPos = cameraSystemData.transform.position;

	// カメラの XZ を海面高さへ揃えて 3D 距離で打ち切られないようにする
	// （高度差も反映したい場合は radius を大きくするか、SeaInput.hlsl 側で Y 距離を減衰させる）
	AddWaveSource({ .position = { cameraPos.x, height, cameraPos.z }, .radius = 5.0f, .velocity = -1.0f });
}

void Sea::Draw()
{
	if (Get<ReflectionRenderManager>().IsReflectionRenderering())
	{
		return;  // 反射描画中は無視する
	}
	Dx11Manager& dx11 = Get<Dx11Manager>();

	// 反射パスが終わったあと（かつ次フレームの RT へ戻す前なら SRV を外してから）
	if (ID3D11ShaderResourceView* reflSrv = Get<ReflectionRenderManager>().GetTexture().Get().pSRV.Get())
	{
		ImGui::Begin("Sea Reflection Debug");
		ImGui::Text("Refl RT");
		ImGui::Image(
			reinterpret_cast<ImTextureID>(reinterpret_cast<uintptr_t>(reflSrv)),
			ImVec2(256.0f, 256.0f)
		);
		ImGui::Text("textureWaveInput");
		ImGui::Image(
			reinterpret_cast<ImTextureID>(reinterpret_cast<uintptr_t>(textureWaveInput.Get().pSRV.Get())),
			ImVec2(256.0f, 256.0f)
		);
		ImGui::Text("textureWavePrev");
		ImGui::Image(
			reinterpret_cast<ImTextureID>(reinterpret_cast<uintptr_t>(textureWavePrev.Get().pSRV.Get())),
			ImVec2(256.0f, 256.0f)
		);
		ImGui::Text("textureWaveOut");
		ImGui::Image(
			reinterpret_cast<ImTextureID>(reinterpret_cast<uintptr_t>(textureWaveOut.Get().pSRV.Get())),
			ImVec2(256.0f, 256.0f)
		);
		ImGui::End();
	}

	{  // 海カメラマテリアル送信
		auto* pMat = static_cast<SeaCameraMaterialProperty*>(materialCamera.Get().pProperty.get());
		CameraSystemData& cameraData = Get<CameraSystem>().Data();

		const Mat4x4 viewProjMatrix = cameraData.viewMatrix * cameraData.projectionMatrix;
		const Mat4x4 invViewProjMatrix = DirectX::XMMatrixInverse(nullptr, viewProjMatrix);

		pMat->Get().SeaCamera_InvViewProjection = invViewProjMatrix;
		pMat->Get().SeaCamera_SeaLevel_MaxDistance_PadX_PadY = { height, 1500.0f, 0.0f, 0.0f };
		dx11.SetMaterial(materialCamera);
	}

	auto* pMat = static_cast<SeaMaterialProperty*>(materialSource.Get().pProperty.get());
	const Vec2Int SIM_SIZE = textureWaveInput.Get().imageSize;
	pMat->Get().SeaMaterial_SimSizeX_SimSizeY = {
		static_cast<float>(SIM_SIZE.x),
		static_cast<float>(SIM_SIZE.y),
		0.0f,
		0.0f
	};
	pMat->Get().SeaMaterial_MeshWorldSizeX_MeshWorldSizeY_MeshWorldSizeZ_MeshResolution = {
		planeScale.x,
		planeScale.y,
		planeScale.z,
		static_cast<float>(resolution)
	};

	// 1. 波源を Input RT に描画（加算前提：0 中心クリア＋Additive）
	dx11.SetRenderTarget(textureWaveInput);
	dx11.ClearRenderTarget(textureWaveInput, Color::BLACK);

	dx11.SetBlendState(BlendStateType_Additive);
	dx11.SetShader(shaderInput);

	for (const auto& [position, radius, velocity] : waveSourceQueue)
	{
		pMat->Get().PosX_PosY_PosZ = { position.x, position.y, position.z };
		pMat->Get().Velocity_Radius = { velocity, radius, 0.0f, 0.0f };

		dx11.SetMaterial(materialSource);
		dx11.DrawVertex(6);
	}
	waveSourceQueue.clear();

	dx11.SetBlendState(BlendStateType_None);

	// 2. 履歴シフト: PrevPrev <- Prev
	dx11.SetRenderTarget(textureWavePrevPrev);
	dx11.SetShader(shaderCopy);
	dx11.SetTexture(textureWavePrev, 0);
	dx11.DrawVertex(6);

	// 3. 履歴シフト: Prev <- Out
	dx11.SetRenderTarget(textureWavePrev);
	dx11.SetShader(shaderCopy);
	dx11.SetTexture(textureWaveOut, 0);
	dx11.DrawVertex(6);

	// 4. 波動計算: Out <- Wave(Prev, PrevPrev, Input)
	dx11.SetRenderTarget(textureWaveOut);
	dx11.SetMaterial(materialSource);
	dx11.SetShader(shaderWave);
	dx11.SetTexture(textureWavePrev, 0);
	dx11.SetTexture(textureWavePrevPrev, 1);
	dx11.SetTexture(textureWaveInput, 2);
	dx11.DrawVertex(6);

	// 5. メイン海面描画
	dx11.ResetRenderTargets();
	dx11.SetSurface(surface);
	dx11.SetMaterial(materialSource);
	{  // 海カメラマテリアル送信
		auto* pMat = static_cast<SeaCameraMaterialProperty*>(materialCamera.Get().pProperty.get());
		CameraSystemData& cameraData = Get<CameraSystem>().Data();

		const Mat4x4 viewProjMatrix = cameraData.viewMatrix * cameraData.projectionMatrix;
		const Mat4x4 invViewProjMatrix = DirectX::XMMatrixInverse(nullptr, viewProjMatrix);

		pMat->Get().SeaCamera_InvViewProjection = invViewProjMatrix;
		pMat->Get().SeaCamera_SeaLevel_MaxDistance_PadX_PadY = { height, 1500.0f, 0.0f, 0.0f };
		dx11.SetMaterial(materialCamera);
	}
	dx11.SetTexture(textureWaveOut, 0);
	dx11.SetTexture(textureNormal, 1);
	dx11.SetTexture(Get<ReflectionRenderManager>().GetTexture(), 2);
	dx11.SetShader(shaderMain);
	dx11.Draw();
}