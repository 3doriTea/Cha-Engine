#include "Camera.hlsli"
#include "Transform.hlsli"
#include "Material/ModelMaterial.hlsli"
#include "Material/FogMaterial.hlsli"
#include "ModelTransform.hlsli"
#include "Vertex/ModelVertex.hlsli"

Texture2D g_texture : register(t0);
SamplerState g_sampler : register(s0);

// 入力
Texture2D    g_InputTexture : register(t2);
SamplerState g_InputSampler : register(s2);

// 1つ前
Texture2D    g_PrevTexture : register(t3);
SamplerState g_PrevSampler : register(s3);

// 2つ前
Texture2D    g_PrevPrevTexture : register(t4);
SamplerState g_PrevPrevSampler : register(s4);

struct VSOutput
{
	float4 pos : SV_Position; // 頂点座標
	float3 worldPos : TEXCOORD1; // ワールド座標
	float4 normal : NORMAL0; // 法線
	float2 uv : TEXCOORD0; // UV座標
};

VSOutput VS(ModelVertex input)
{
	VSOutput output;

	float4 worldPos;
	float4 worldNormal;
	worldPos = input.pos;
	worldNormal = input.normal;

	output.normal = normalize(worldNormal);
	output.worldPos = worldPos.xyz;
	output.pos = mul(worldPos, Camera_ViewProjection);

	
	output.uv = input.uv;
	
	return output;
}

float4 PS(VSOutput input) : SV_Target0
{
	//{  // ディザ透過処理
	//	// カメラの位置を取得
	//	float3 cameraPos = Camera_Position.xyz; // もしくはカメラインクルード内の変数

	//	// カメラとピクセルの距離を計算
	//	float distToCamera = distance(cameraPos, input.worldPos.xyz);

	//	// 距離に応じたフェード係数 0.0f..1.0f を計算
	//	float minDist = 0.5f;
	//	float maxDist = 1.5f;
	//	float ditherAlpha = saturate((distToCamera - minDist) / (maxDist - minDist));

	//	// ベイヤーディザによるクリッピング判定
	//	uint2 screenPos = (uint2) input.pos.xy;
	//	float ditherThreshold = GetBayerDitherValue(screenPos);

	//	if (ditherAlpha < ditherThreshold)
	//	{
	//		clip(-1.0f); // カメラに近づいたピクセルをドット状に削る
	//	}
	//}

	//float2 pixPos = 

	float2 stride = float2(1.0f, 1.0f);

	float4 prev = (g_PrevTexture.Sample(g_PrevSampler, input.uv.xy) * 2) - 1;
	float value = (prev.r * 2 -
				(g_PrevPrevTexture.Sample(g_PrevPrevSampler, input.uv.xy).r * 2 - 1) +
				((g_PrevTexture.Sample(g_PrevSampler, float2(input.uv.x + stride.x, input.uv.y)).r * 2 - 1) +
				(g_PrevTexture.Sample(g_PrevSampler, float2(input.uv.x - stride.x, input.uv.y)).r * 2 - 1) +
				(g_PrevTexture.Sample(g_PrevSampler, float2(input.uv.x, input.uv.y + stride.y)).r * 2 - 1) +
				(g_PrevTexture.Sample(g_PrevSampler, float2(input.uv.x, input.uv.y - stride.y)).r * 2 - 1) -
				prev.r * 4) * (0.1));
	value += (g_InputTexture.Sample(g_InputSampler, input.uv.xy).r * 2) - 1;
	value *= 0.992f;
	value = (value + 1) * 0.5f;

	return float4(value, value, value, value);
	
	//float input = g_PrevTexture.Sample(g_PrevSampler, input.uv.xy).r;
	//float prev = g_PrevTexture.Sample(g_PrevSampler, input.uv.xy).r;
	//float prevPrev = g_PrevPrevTexture.Sample(g_PrevPrevSampler, input.uv.xy).r;


	
	//float4 mapColor = g_texture.Sample(g_sampler, input.uv);

	//return mapColor;

	//float3 normal = mapColor.xyz;
	//float3 pos = input.worldPos;
	//pos = pos + normal;
	
	//float4 diffuseColor = float4(0.0f, 0.0f, 1.0f, 1.0f);

	//diffuseColor.rgb = RenderFog(diffuseColor.rgb, input.worldPos, Camera_Position.xyz);
	//diffuseColor.rgb += ModelMaterial_AddColor.rgb;
	//return diffuseColor;
}
