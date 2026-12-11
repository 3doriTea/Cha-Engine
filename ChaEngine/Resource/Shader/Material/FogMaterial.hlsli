#include "LightMaterial.hlsli"
#include "../Camera.hlsli"

// フォグのマテリアル
cbuffer FogMaterial : register(b8)
{
    float4 FogMaterial_FogBegin_FogEnd;
}

float3 RenderFog(float3 finalColor, float3 worldPos)
{
    // 1. カメラとピクセルの世界座標の距離を計算
	// ※Camera_PositionはCamera.hlsli内で定義されているカメラの座標変数名に合わせて適宜変更してください
    float dist = distance(Camera_Position.xyz, worldPos);
	
	// 2. フォグの開始距離と終了距離を設定 (ゲームの規模に合わせて数値を調整してください)
    float fogStart = 10.0f; // これより手前はくっきり見える
    float fogEnd = 100.0f; // これより奥は完全にフォグの色になる
	
	// 3. 距離に応じたフォグの濃さ (0.0 ～ 1.0) を計算
    float fogFactor = saturate((dist - fogStart) / (fogEnd - fogStart));
	
	// 4. 遠くを「薄く」するための色（背景の空の色や、薄いグレーなど）
    float3 fogColor = float3(0.6f, 0.7f, 0.8f); // 例：淡い水色/グレー
	
	// 5. 元の色とフォグの色を線形補間する
    finalColor = lerp(finalColor, fogColor, fogFactor);
	
    return finalColor;
}
