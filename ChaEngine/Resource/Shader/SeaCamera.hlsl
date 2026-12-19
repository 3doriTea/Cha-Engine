#include "Camera.hlsli"
#include "Transform.hlsli"
#include "Material/ModelMaterial.hlsli"
#include "Material/FogMaterial.hlsli"
#include "ModelTransform.hlsli"
#include "Vertex/ModelVertex.hlsli"
#include "Material/TimeMaterial.hlsli"
#include "Material/SeaMaterial.hlsli"
#include "Material/SeaCameraMaterial.hlsli"
#include "SeaRender.hlsli"

struct VSOutput
{
	float4 pos : SV_Position;
	float3 worldPos : TEXCOORD1;
	float4 clipPos : TEXCOORD5;
	float4 normal : NORMAL0;
	float2 uv : TEXCOORD0;
	float2 waveUv : TEXCOORD2;
	float waveH : TEXCOORD3;
	float distFade : TEXCOORD4;
};

// 画面格子 UV (0..1) をカメラ視錐台から海面 y = seaLevel へ投影
float3 ProjectGridToSeaPlane(float2 uv, float seaLevel, float maxDist, float overscan, out bool hitHorizon)
{
	hitHorizon = false;

	float2 ndc = uv * 2.0f - 1.0f;
	ndc.y = -ndc.y;
	ndc *= overscan;

	float4 nearH = mul(float4(ndc, 0.0f, 1.0f), SeaCamera_InvViewProjection);
	float4 farH = mul(float4(ndc, 1.0f, 1.0f), SeaCamera_InvViewProjection);

	float3 nearPos = nearH.xyz / max(nearH.w, 1e-5f);
	float3 farPos = farH.xyz / max(farH.w, 1e-5f);

	float3 camPos = Camera_Position.xyz;
	float3 rayDir = normalize(farPos - nearPos);

	if (rayDir.y >= -1e-4f)
	{
		hitHorizon = true;
		float2 flatDir = normalize(rayDir.xz + float2(1e-5f, 0.0f));
		return float3(camPos.x + flatDir.x * maxDist, seaLevel, camPos.z + flatDir.y * maxDist);
	}

	float t = (seaLevel - camPos.y) / rayDir.y;
	if (t < 0.0f || t > maxDist)
	{
		hitHorizon = true;
		t = maxDist;
	}

	return camPos + rayDir * t;
}

VSOutput VS(ModelVertex input)
{
	VSOutput output;

	const float seaLevel = SeaCamera_SeaLevel_MaxDistance_PadX_PadY.x;
	const float maxDist = max(SeaCamera_SeaLevel_MaxDistance_PadX_PadY.y, 100.0f);

	bool hitHorizon = false;
	const float overscan = 2.18f;
	float3 baseWorld = ProjectGridToSeaPlane(input.uv, seaLevel, maxDist, overscan, hitHorizon);

	// SeaRender.hlsli の ComputeWaveUV（MeshWorldSize.xz 基準）に統一
	float2 waveUv = ComputeWaveUV(baseWorld.xz);
	float waveH = SampleWaveHeightLevel0(waveUv);

	float dist = length(baseWorld.xz - Camera_Position.xz);
	float distFade = hitHorizon ? 0.0f : (1.0f - smoothstep(maxDist * 0.15f, maxDist * 0.85f, dist));

	const float waveHeightScale = 3.0f;
	float3 worldPos = baseWorld;

	float2 toCamXZ = Camera_Position.xz - baseWorld.xz;
	float camDist = max(length(toCamXZ), 1e-3f);
	float2 camDirXZ = toCamXZ / camDist;
	float nearBoost = saturate(1.0f - camDist / 40.0f);
	worldPos.xz -= camDirXZ * (abs(waveH) * waveHeightScale * 1.5f * nearBoost * distFade);
	worldPos.y += waveH * waveHeightScale * distFade;

	output.worldPos = worldPos;
	float4 clipPos = mul(float4(worldPos, 1.0f), Camera_ViewProjection);
	output.pos = clipPos;
	output.clipPos = clipPos;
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
	float3 N = ComputeSeaNormal(input.worldPos, input.waveUv, input.waveH, time, input.distFade);
	return ShadeSeaSurface(input.worldPos, N, input.clipPos);
}
