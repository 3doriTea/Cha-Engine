// フォグのマテリアル
cbuffer FogMaterial : register(b8)
{
    float4 FogMaterial_FogBegin_FogEnd;
    float4 FogMaterial_FogColor;
}

float3 RenderFog(float3 finalColor, float3 worldPos, float3 cameraPos)
{
    // カメラとピクセルの世界座標の距離を計算
    float dist = distance(cameraPos, worldPos);
	
	// フォグの開始距離と終了距離を設定 (ゲームの規模に合わせて数値を調整してください)
    float fogStart = FogMaterial_FogBegin_FogEnd.x; // これより手前はくっきり見える
    float fogEnd = FogMaterial_FogBegin_FogEnd.y; // これより奥は完全にフォグの色になる
	
	// 距離に応じたフォグの濃さ (0.0 ～ 1.0) を計算
    float fogFactor = saturate((dist - fogStart) / (fogEnd - fogStart));
	
	// 遠くを「薄く」するための色（背景の空の色や、薄いグレーなど）
    float3 fogColor = FogMaterial_FogColor.rgb;
    
	// 元の色とフォグの色を線形補間する
    finalColor = lerp(finalColor, fogColor, fogFactor);
	
    return finalColor;
}
