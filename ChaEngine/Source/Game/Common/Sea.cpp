#include "pch\pch.h"
#include "Sea.h"
#include "Sea/SeaMaterial.h"
#include "Sea/SeaCameraMaterial.h"

void Sea::Start()
{
	surfacePlane.SetResolution(256);
	surfacePlane.SetScale(Vec3{ 300, 30, 300 });
	surfacePlane.Regenerate();

	Dx11Manager& dx11 = Get<Dx11Manager>();
	dx11.ClearRenderTarget(textureWaveInput,    Color{ 0.5f, 0.5f, 0.5f, 1.0f });
	dx11.ClearRenderTarget(textureWavePrev,     Color{ 0.5f, 0.5f, 0.5f, 1.0f });
	dx11.ClearRenderTarget(textureWavePrevPrev, Color{ 0.5f, 0.5f, 0.5f, 1.0f });
	dx11.ClearRenderTarget(textureWaveOut,      Color{ 0.5f, 0.5f, 0.5f, 1.0f });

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
		AddWaveSource({ .position = { 50.0f, 0.0f, 50.0f }, .radius = 15.0f, .velocity = 1.0f });
	}

	Vec3 cameraPos = Get<CameraSystem>().Data().transform.position;
	AddWaveSource({ .position = cameraPos, .radius = 15.0f, .velocity = -1.0f });
}

void Sea::Draw()
{
	Dx11Manager& dx11 = Get<Dx11Manager>();

	{  // 海カメラマテリアル送信
		auto* pMat = static_cast<SeaCameraMaterialProperty*>(materialCamera.Get().pProperty.get());
		CameraSystemData& cameraData = Get<CameraSystem>().Data();

		Mat4x4 viewProjMatrix = cameraData.viewMatrix * cameraData.projectionMatrix;
		Mat4x4 invViewProjMatrix = DirectX::XMMatrixInverse(nullptr, viewProjMatrix);

		pMat->Get().SeaCamera_InvViewProjection = invViewProjMatrix;
		pMat->Get().SeaCamera_SeaLevel_MaxDistance_PadX_PadY = { 0.0f, 1500.0f, 0.0f, 0.0f };
		dx11.SetMaterial(materialCamera);
	}

	// 1. 波源を Input RT に描画
	dx11.SetRenderTarget(textureWaveInput);
	dx11.ClearRenderTarget(textureWaveInput, Color::BLACK);

	dx11.SetShader(shaderInput);
	auto* pMat = static_cast<SeaMaterialProperty*>(materialSource.Get().pProperty.get());
	for (const auto& [position, radius, velocity] : waveSourceQueue)
	{
		pMat->Get().PosX_PosY_PosZ = { position.x, position.y, position.z };
		pMat->Get().Velocity_Radius = { velocity, radius, 0.0f, 0.0f };

		dx11.SetMaterial(materialSource);
		dx11.SetShader(shaderInput);
		dx11.DrawVertex(6);
	}
	waveSourceQueue.clear();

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
	dx11.SetShader(shaderWave);
	dx11.SetTexture(textureWavePrev, 0);
	dx11.SetTexture(textureWavePrevPrev, 1);
	dx11.SetTexture(textureWaveInput, 2);
	dx11.DrawVertex(6);

	// 5. メイン海面描画（まずは Out を素通しで確認）
	dx11.ResetRenderTargets();
	dx11.SetSurface(surface);
	dx11.SetTexture(textureWaveOut, 0);
	dx11.SetTexture(textureNormal, 1);
	dx11.SetShader(shaderMain);
	dx11.Draw();
}

//
//void Sea::Draw()
//{
//#if 1
//	Dx11Manager& dx11 = Get<Dx11Manager>();
//	dx11.SetSurface(surface);
//
//	// 1. 履歴シフト（RTV/SRVの競合を避けるため、必要に応じてResetRenderTargetsを挟む）
//	dx11.ResetRenderTargets();
//	dx11.SetTexture(textureWavePrev, 0);
//	dx11.SetRenderTarget(textureWavePrevPrev);
//	dx11.SetShader(shaderCopy);
//	dx11.Draw();
//
//	dx11.ResetRenderTargets();
//	dx11.SetTexture(textureWaveOut, 0);
//	dx11.SetRenderTarget(textureWavePrev);
//	dx11.SetShader(shaderCopy);
//	dx11.Draw();
//
//	// 2. 今フレームの波源を textureWaveInput へ描画（クリア → 加算合成推奨）
//	dx11.ResetRenderTargets();
//	dx11.SetRenderTarget(textureWaveInput);
//	dx11.SetShader(shaderInput);
//
//	auto* pMat = static_cast<SeaMaterialProperty*>(materialSource.Get().pProperty.get());
//	for (const auto& [position, radius, velocity] : waveSourceQueue)
//	{
//		pMat->Get().PosX_PosY_PosZ = { position.x, position.y, position.z };
//		pMat->Get().Velocity_Radius = { velocity, radius, 0.0f, 0.0f };
//		dx11.SetMaterial(materialSource);
//		dx11.Draw();
//	}
//	waveSourceQueue.clear();
//
//	// 3. 波動演算 → textureWaveOut
//	dx11.ResetRenderTargets();
//	dx11.SetTexture(textureWaveInput, 2);
//	dx11.SetTexture(textureWavePrev, 3);
//	dx11.SetTexture(textureWavePrevPrev, 4);
//	dx11.SetRenderTarget(textureWaveOut);
//	dx11.SetShader(shaderWave);
//	dx11.Draw();
//
//	// 4. 海面描画（t0 に textureWaveOut をバインド）
//	dx11.ResetRenderTargets();
//	dx11.SetTexture(textureWaveOut, 0);
//	dx11.SetShader(shaderMain);
//	dx11.Draw();
//#endif
//}
