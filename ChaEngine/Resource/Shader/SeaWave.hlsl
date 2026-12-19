#include "Camera.hlsli"
#include "Transform.hlsli"
#include "Material/ModelMaterial.hlsli"
#include "Material/FogMaterial.hlsli"
#include "ModelTransform.hlsli"
#include "Vertex/ModelVertex.hlsli"

// 入力
Texture2D g_InputTexture : register(t2);
SamplerState g_InputSampler : register(s2);

// 1つ前
Texture2D g_PrevTexture : register(t0);
SamplerState g_PrevSampler : register(s0);

// 2つ前
Texture2D g_PrevPrevTexture : register(t1);
SamplerState g_PrevPrevSampler : register(s1);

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
	float2 texSize = float2(2048.0f, 2048.0f);
	float2 stride = 1.0f / texSize;

	float prev = g_PrevTexture.Sample(g_PrevSampler, input.uv).r * 2.0f - 1.0f;
	float prevPrev = g_PrevPrevTexture.Sample(g_PrevPrevSampler, input.uv).r * 2.0f - 1.0f;

	float n = g_PrevTexture.Sample(g_PrevSampler, input.uv + float2(0.0f, stride.y)).r * 2.0f - 1.0f;
	float s = g_PrevTexture.Sample(g_PrevSampler, input.uv + float2(0.0f, -stride.y)).r * 2.0f - 1.0f;
	float e = g_PrevTexture.Sample(g_PrevSampler, input.uv + float2(stride.x, 0.0f)).r * 2.0f - 1.0f;
	float w = g_PrevTexture.Sample(g_PrevSampler, input.uv + float2(-stride.x, 0.0f)).r * 2.0f - 1.0f;

	float laplacian = (n + s + e + w) - 4.0f * prev;
	float value = prev * 2.0f - prevPrev + laplacian * 0.1f;

	// 入力は 0 中心で加算（-1..1 に変換しない）
	float waveInput = g_InputTexture.Sample(g_InputSampler, input.uv).r;
	value = (value + waveInput) * 0.992f;

	return saturate((value + 1.0f) * 0.5f).xxxx;
}
