#include "Camera.hlsli"
#include "Transform.hlsli"
#include "Material/ModelMaterial.hlsli"
#include "Material/FogMaterial.hlsli"
#include "ModelTransform.hlsli"
#include "Vertex/ModelVertex.hlsli"
#include "Material/TimeMaterial.hlsli"
#include "Material/SeaCameraMaterial.hlsli"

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
	float2 waveUv : TEXCOORD2;
	float waveH : TEXCOORD3;
	float distFade : TEXCOORD4; // 遠方での頂点変位・エイリアシング減衰
};

// ワールド XZ -> シミュレーション UV（リピート前提）
float2 ComputeWaveUV(float2 worldXZ)
{
	const float2 simOrigin = float2(0.0f, 0.0f);
	const float2 simSize = float2(100.0f, 100.0f);
	return (worldXZ - simOrigin) / simSize;
}

// 画面格子 UV (0..1) をカメラ視錐台から海面 y = seaLevel へ投影
// 視錐台より少し広く（overscan）取って、波の上下動で下端が抜けないようにする
float3 ProjectGridToSeaPlane(float2 uv, float seaLevel, float maxDist, float overscan, out bool hitHorizon)
{
	hitHorizon = false;

	float2 ndc = uv * 2.0f - 1.0f;
	ndc.y = -ndc.y; // DirectX UV -> NDC Y
	ndc *= overscan; // 例: 1.15f で画面外へスカートを逃がす

	float4 nearH = mul(float4(ndc, 0.0f, 1.0f), SeaCamera_InvViewProjection);
	float4 farH = mul(float4(ndc, 1.0f, 1.0f), SeaCamera_InvViewProjection);

	float3 nearPos = nearH.xyz / max(nearH.w, 1e-5f);
	float3 farPos = farH.xyz / max(farH.w, 1e-5f);

	float3 camPos = Camera_Position.xyz;
	float3 rayDir = normalize(farPos - nearPos);

	// 地平線より上を向くレイは遠方の海面終端へ逃がす
	if (rayDir.y >= -1e-4f)
	{
		hitHorizon = true;
		float2 flatDir = normalize(rayDir.xz + float2(1e-5f, 0.0f));
		return float3(camPos.x + flatDir.x * maxDist, seaLevel, camPos.z + flatDir.y * maxDist);
	}

	float t = (seaLevel - camPos.y) / rayDir.y;
	if (t < 0.0f)
	{
		hitHorizon = true;
		t = maxDist;
	}
	else if (t > maxDist)
	{
		hitHorizon = true;
		t = maxDist;
	}

	return camPos + rayDir * t;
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

	float maxDist = max(SeaCamera_SeaLevel_MaxDistance_PadX_PadY.y, 100.0f);
	bool hitHorizon = false;

	const float overscan = 1.18f; // 画面端から少し外へ拡張
	float3 baseWorld = ProjectGridToSeaPlane(input.uv, SeaCamera_SeaLevel_MaxDistance_PadX_PadY.x, maxDist, overscan, hitHorizon);

	// ワールド座標固定の波高 UV でサンプリング
	float2 waveUv = ComputeWaveUV(baseWorld.xz);
	float h01 = g_Texture.SampleLevel(g_Sampler, waveUv, 0).r;
	float waveH = h01 * 2.0f - 1.0f;

	// カメラ距離に応じた減衰（手前は密集・変位強、遠方は破綻防止で抑える）
	float dist = length(baseWorld.xz - Camera_Position.xz);
	float distFade = 1.0f - smoothstep(maxDist * 0.15f, maxDist * 0.85f, dist);
	if (hitHorizon)
	{
		distFade = 0.0f;
	}

	const float waveHeightScale = 3.0f;
	float3 worldPos = baseWorld;

	// 波が上下したときに手前側の頂点が視錐台から抜けないよう、XZ をカメラ後方へわずかに逃がす
	float2 toCamXZ = Camera_Position.xz - baseWorld.xz;
	float camDist = max(length(toCamXZ), 1e-3f);
	float2 camDirXZ = toCamXZ / camDist;
	float nearBoost = saturate(1.0f - camDist / 40.0f);
	worldPos.xz -= camDirXZ * (abs(waveH) * waveHeightScale * 1.5f * nearBoost * distFade);
	worldPos.y += waveH * waveHeightScale * distFade;

	output.worldPos = worldPos;
	output.pos = mul(float4(worldPos, 1.0f), Camera_ViewProjection);
	output.normal = float4(0.0f, 1.0f, 0.0f, 0.0f);
	output.uv = input.uv;
	output.waveUv = waveUv;
	output.waveH = waveH;
	output.distFade = distFade;
	return output;
}

float4 PS(VSOutput input) : SV_Target0
{
	float time = TimeMaterial_Time.x;

	// 1. ワールド固定 waveUv の中央差分から波の法線を復元
	const float2 texSize = float2(256.0f, 256.0f);
	const float2 stride = 1.0f / texSize;
	const float gradGain = 10.0f * input.distFade;

	float hL = g_Texture.Sample(g_Sampler, input.waveUv + float2(-stride.x, 0.0f)).r * 2.0f - 1.0f;
	float hR = g_Texture.Sample(g_Sampler, input.waveUv + float2(stride.x, 0.0f)).r * 2.0f - 1.0f;
	float hD = g_Texture.Sample(g_Sampler, input.waveUv + float2(0.0f, -stride.y)).r * 2.0f - 1.0f;
	float hU = g_Texture.Sample(g_Sampler, input.waveUv + float2(0.0f, stride.y)).r * 2.0f - 1.0f;

	float3 waveNormal = normalize(float3((hL - hR) * gradGain, 1.0f, (hD - hU) * gradGain));

	// 2. ワールド XZ 基準のスクロールディテール法線（t1）を RNM 合成
	float detailFade = lerp(0.35f, 1.0f, input.distFade);
	float3 nA = SampleWorldScrollNormal(input.worldPos.xz, time, 0.08f, float2(0.04f, 0.025f), 1.4f * detailFade);
	float3 nB = SampleWorldScrollNormal(input.worldPos.xz, time, 0.22f, float2(-0.05f, 0.07f), 1.0f * detailFade);
	float3 nXY = BlendNormalsRNM(float3(nA.x, nA.z, nA.y), float3(nB.x, nB.z, nB.y));
	float3 detailNormal = normalize(float3(nXY.x, nXY.z, nXY.y));

	// 波が立っている場所ほど SeaWave 側の法線を強く出す
	float waveMask = saturate(abs(input.waveH) * 4.0f) * input.distFade;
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
