#include "Camera.hlsli"
#include "Transform.hlsli"
#include "Material/ModelMaterial.hlsli"
#include "Material/FogMaterial.hlsli"
#include "ModelTransform.hlsli"
#include "Vertex/ModelVertex.hlsli"
#include "Material/TimeMaterial.hlsli"

// SeaWave.hlsl の出力（0.5 中心の UNORM 波高テクスチャ）
Texture2D g_Texture : register(t0);
SamplerState g_Sampler : register(s0);

// パーリン＋ワーリン合成ノーマルマップ（タンジェント空間 [0,1]）
Texture2D g_TextureNormal : register(t1);
SamplerState g_SamplerNormal : register(s1);

struct VSOutput
{
	float4 pos : SV_Position;
	float3 worldPos : TEXCOORD1;
	float4 normal : NORMAL0;
	float2 uv : TEXCOORD0;
	float waveH : TEXCOORD2;
	// テスト
	float rawH01 : TEXCOORD3;
};

// Reoriented Normal Mapping (RNM) で法線同士を合成
float3 BlendNormalsRNM(float3 n1, float3 n2)
{
	n1 = normalize(n1);
	n2 = normalize(n2);
	float3 t = n1 + float3(0.0f, 0.0f, 1.0f);
	float3 u = n2 * float3(-1.0f, -1.0f, 1.0f);
	return normalize(t * dot(t, u) / max(t.z, 1e-4f) - u);
}

// ノーマルマップをスクロールしてワールド上向き (x, y, z) へ変換
float3 SampleScrollNormal(float2 uv, float time, float scale, float2 speed, float strength)
{
	float2 scrollUv = uv * scale + speed * time;
	float3 n = g_TextureNormal.Sample(g_SamplerNormal, scrollUv).xyz * 2.0f - 1.0f;
	n.xy *= strength;
	n = normalize(n);
	return normalize(float3(n.x, max(n.z, 0.15f), n.y));
}

VSOutput VS(ModelVertex input)
{
	VSOutput output;

	float4 worldPos = input.pos;

	// SeaWave 出力（0.5 中心 -> -1..+1）を頂点単位でサンプリング
	float h01 = g_Texture.SampleLevel(g_Sampler, input.uv, 0).r;
	float waveH = h01 * 2.0f - 1.0f;

	const float waveHeightScale = 3.0f;
	worldPos.y += waveH * waveHeightScale;

	output.worldPos = worldPos.xyz;
	output.pos = mul(worldPos, Camera_ViewProjection);
	output.normal = float4(0.0f, 1.0f, 0.0f, 0.0f);
	output.uv = input.uv;
	output.waveH = waveH;
	
	return output;
}

float4 PS(VSOutput input) : SV_Target0
{
	float time = TimeMaterial_Time.x;

	// 1. SeaWave 出力（t0）の n x n 中央差分から波の法線を復元
	const float2 texSize = float2(2048.0f, 2048.0f);
	const float2 stride = 1.0f / texSize;
	const float gradGain = 10.0f;

	float hL = g_Texture.Sample(g_Sampler, input.uv + float2(-stride.x, 0.0f)).r * 2.0f - 1.0f;
	float hR = g_Texture.Sample(g_Sampler, input.uv + float2(stride.x, 0.0f)).r * 2.0f - 1.0f;
	float hD = g_Texture.Sample(g_Sampler, input.uv + float2(0.0f, -stride.y)).r * 2.0f - 1.0f;
	float hU = g_Texture.Sample(g_Sampler, input.uv + float2(0.0f, stride.y)).r * 2.0f - 1.0f;

	float3 waveNormal = normalize(float3((hL - hR) * gradGain, 1.0f, (hD - hU) * gradGain));

	// 2. スクロールするディテール法線（t1）を RNM 合成
	float3 nA = SampleScrollNormal(input.uv, time, 2.5f, float2(0.04f, 0.025f), 1.4f);
	float3 nB = SampleScrollNormal(input.uv, time, 6.0f, float2(-0.05f, 0.07f), 1.0f);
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
