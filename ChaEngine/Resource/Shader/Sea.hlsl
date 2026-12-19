#include "Camera.hlsli"
#include "Transform.hlsli"
#include "Material/ModelMaterial.hlsli"
#include "Material/FogMaterial.hlsli"
#include "ModelTransform.hlsli"
#include "Vertex/ModelVertex.hlsli"
#include "Material/TimeMaterial.hlsli"
#include "Material/SeaMaterial.hlsli"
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
};

VSOutput VS(ModelVertex input)
{
	VSOutput output;

	float4 worldPos = input.pos;

	// SeaRender.hlsli の ComputeWaveUV（MeshWorldSize.xz 基準）に統一
	float2 waveUv = ComputeWaveUV(worldPos.xz);
	float waveH = SampleWaveHeightLevel0(waveUv);

	// メッシュスケール用 Y と波高スケールは別管理にしておく
	const float waveHeightScale = 3.0f;
	worldPos.y += waveH * waveHeightScale;

	output.worldPos = worldPos.xyz;
	float4 clipPos = mul(worldPos, Camera_ViewProjection);
	output.pos = clipPos;
	output.clipPos = clipPos;
	output.normal = float4(0.0f, 1.0f, 0.0f, 0.0f);
	output.uv = input.uv;
	output.waveUv = waveUv;
	output.waveH = waveH;
	return output;
}

float4 PS(VSOutput input) : SV_Target0
{
	float time = TimeMaterial_Time.x;
	float3 N = ComputeSeaNormal(input.worldPos, input.waveUv, input.waveH, time, 1.0f);
	return ShadeSeaSurface(input.worldPos, N, input.clipPos);
}
