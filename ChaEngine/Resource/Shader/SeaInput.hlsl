#include "Camera.hlsli"
#include "Material/SeaMaterial.hlsli"
#include "Vertex/ModelVertex.hlsli"

struct VSOutput
{
	float4 pos : SV_Position;
	float2 uv : TEXCOORD0;
};

VSOutput VS(uint vertexID : SV_VertexID)
{
	float2 quadPos[6] =
	{
		float2(-1.0f, 1.0f),
		float2(1.0f, 1.0f),
		float2(-1.0f, -1.0f),
		float2(1.0f, 1.0f),
		float2(1.0f, -1.0f),
		float2(-1.0f, -1.0f),
	};

	float2 quadUV[6] =
	{
		float2(0.0f, 0.0f),
		float2(1.0f, 0.0f),
		float2(0.0f, 1.0f),
		float2(1.0f, 0.0f),
		float2(1.0f, 1.0f),
		float2(0.0f, 1.0f),
	};

	VSOutput output;
	output.pos = float4(quadPos[vertexID], 0.0f, 1.0f);
	output.uv = quadUV[vertexID];
	return output;
}

float4 PS(VSOutput input) : SV_Target0
{
	const float2 seaSize = float2(100.0f, 100.0f);

	// SeaCamera.hlsl の ComputeWaveUV と同じ基準（origin = (0, 0) 前提）に折り返す
	float2 p = frac(input.uv) * seaSize;
	float2 s = frac(SeaMaterial_PosX_PosY_PosZ.xz / seaSize) * seaSize;

	// 各軸の最短周期距離（境界をまたぐ折り返しを考慮）
	float2 delta = abs(p - s);
	delta = min(delta, seaSize - delta);
	float dist = length(delta);

	float velocity = SeaMaterial_Velocity_Radius.x;
	float radius = max(SeaMaterial_Velocity_Radius.y, 0.001f);

	// 中心ほど強い滑らかな波源（符号を維持した -1..1）
	float falloff = saturate(1.0f - (dist / radius));
	float signedAmp = falloff * falloff * velocity;

	// UNORM RT でも -1..1 を保持できるよう 0.5 中心へパック
	float packed = saturate(signedAmp * 0.5f + 0.5f);
	return float4(packed, packed, packed, 1.0f);
}
