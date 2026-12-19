#include "Camera.hlsli"
#include "Transform.hlsli"
#include "Material/ModelMaterial.hlsli"
#include "Material/FogMaterial.hlsli"
#include "ModelTransform.hlsli"
#include "Vertex/ModelVertex.hlsli"
#include "Material/TimeMaterial.hlsli"

// SeaWave.hlsl の出力（0.5 中心の UNORM 波高テクスチャ・WRAP 前提）
Texture2D g_Texture : register(t0);
SamplerState g_Sampler : register(s0);

// パーリン＋ワーリン合成ノーマルマップ（タンジェント空間 [0,1]・WRAP 前提）
Texture2D g_TextureNormal : register(t1);
SamplerState g_SamplerNormal : register(s1);

struct VSOutput
{
	float4 pos : SV_Position;
	float3 worldPos : TEXCOORD1;
	float4 normal : NORMAL0;
	float2 uv : TEXCOORD0;
	float2 waveUv : TEXCOORD2; // ワールド固定の波高サンプリングUV
	float waveH : TEXCOORD3;
};

// ワールド XZ -> シミュレーション UV（リピート前提）
float2 ComputeWaveUV(float2 worldXZ)
{
	// 1タイルあたりのワールドサイズ（例: 100m x 100m なら 100.0f）
	const float2 simOrigin = float2(0.0f, 0.0f);
	const float2 simSize = float2(100.0f, 100.0f);
	return (worldXZ - simOrigin) / simSize;
}

// Reoriented Normal Mapping (RNM) で法線同士を合成
float3 BlendNormalsRNM(float3 n1, float3 n2)
{
	n1 = normalize(n1);
	n2 = normalize(n2);
	float3 t = n1 + float3(0.0f, 0.0f, 1.0f);
	float3 u = n2 * float3(-1.0f, -1.0f, 1.0f);
	return normalize(t * dot(t, u) / max(t.z, 1e-4f) - u);
}

// ワールド XZ 基準でノーマルマップをスクロール＆変換
float3 SampleWorldScrollNormal(float2 worldXZ, float time, float invScale, float2 speed, float strength)
{
	float2 scrollUv = worldXZ * invScale + speed * time;
	float3 n = g_TextureNormal.Sample(g_SamplerNormal, scrollUv).xyz * 2.0f - 1.0f;
	n.xy *= strength;
	n = normalize(n);
	return normalize(float3(n.x, max(n.z, 0.15f), n.y));
}

VSOutput VS(ModelVertex input)
{
	VSOutput output;

	// 現状の前提を維持（SurfacePlane にワールド行列が掛かる場合はここで適用）
	float4 worldPos = input.pos;

	// ワールド座標固定の波高 UV でサンプリング
	float2 waveUv = ComputeWaveUV(worldPos.xz);
	float h01 = g_Texture.SampleLevel(g_Sampler, waveUv, 0).r;
	float waveH = h01 * 2.0f - 1.0f;

	const float waveHeightScale = 3.0f;
	worldPos.y += waveH * waveHeightScale;

	output.worldPos = worldPos.xyz;
	output.pos = mul(worldPos, Camera_ViewProjection);
	output.normal = float4(0.0f, 1.0f, 0.0f, 0.0f);
	output.uv = input.uv;
	output.waveUv = waveUv;
	output.waveH = waveH;
	return output;
}

float4 PS(VSOutput input) : SV_Target0
{
	float time = TimeMaterial_Time.x;

	// 1. ワールド固定 waveUv の中央差分から波の法線を復元
	const float2 texSize = float2(256.0f, 256.0f);
	const float2 stride = 1.0f / texSize;
	const float gradGain = 10.0f;

	float hL = g_Texture.Sample(g_Sampler, input.waveUv + float2(-stride.x, 0.0f)).r * 2.0f - 1.0f;
	float hR = g_Texture.Sample(g_Sampler, input.waveUv + float2(stride.x, 0.0f)).r * 2.0f - 1.0f;
	float hD = g_Texture.Sample(g_Sampler, input.waveUv + float2(0.0f, -stride.y)).r * 2.0f - 1.0f;
	float hU = g_Texture.Sample(g_Sampler, input.waveUv + float2(0.0f, stride.y)).r * 2.0f - 1.0f;

	float3 waveNormal = normalize(float3((hL - hR) * gradGain, 1.0f, (hD - hU) * gradGain));

	// 2. ワールド XZ 基準のスクロールディテール法線（t1）を RNM 合成
	float3 nA = SampleWorldScrollNormal(input.worldPos.xz, time, 0.08f, float2(0.04f, 0.025f), 1.4f);
	float3 nB = SampleWorldScrollNormal(input.worldPos.xz, time, 0.22f, float2(-0.05f, 0.07f), 1.0f);
	float3 nXY = BlendNormalsRNM(float3(nA.x, nA.z, nA.y), float3(nB.x, nB.z, nB.y));
	float3 detailNormal = normalize(float3(nXY.x, nXY.z, nXY.y));

	// 波が立っている場所ほど SeaWave 側の法線を強く出す
	float waveMask = saturate(abs(input.waveH) * 4.0f);
	float3 N = normalize(lerp(detailNormal, waveNormal, lerp(0.15f, 0.85f, waveMask)));

	// 3. ライティング（#30AFFF + Blinn-Phong）
	const float3 lightDir = normalize(float3(0.25f, -1.0f, 0.15f));
	const float3 L = -lightDir;

	float3 V = normalize(Camera_Position.xyz - input.worldPos);
	float3 H = normalize(L + V);

	const float3 seaColor = float3(0x30 / 255.0f, 0xAF / 255.0f, 0xFF / 255.0f); // #30AFFF
	const float ndotl = saturate(dot(N, L));
	const float ndoth = saturate(dot(N, H));

	float3 diffuse = seaColor * (0.25f + 0.75f * ndotl);
	float3 specular = float3(1.0f, 1.0f, 1.0f) * pow(ndoth, 128.0f) * 0.9f * ndotl;
	float3 finalColor = diffuse + specular;

	finalColor = finalColor / (1.0f + finalColor * 0.25f);
	return float4(finalColor, 1.0f);
}
