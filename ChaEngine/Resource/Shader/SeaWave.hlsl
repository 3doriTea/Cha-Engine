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

float2 WrapUV(float2 uv)
{
	return frac(uv);
}

float SampleHeightSigned(Texture2D tex, SamplerState samp, float2 uv)
{
	return tex.Sample(samp, WrapUV(uv)).r * 2.0f - 1.0f;
}

float4 PS(VSOutput input) : SV_Target0
{
	const float2 texSize = float2(2048.0f, 2048.0f);
	const float2 stride = 1.0f / texSize;

	float2 baseUV = WrapUV(input.uv);

	float prev = SampleHeightSigned(g_PrevTexture, g_PrevSampler, baseUV);
	float prevPrev = SampleHeightSigned(g_PrevPrevTexture, g_PrevPrevSampler, baseUV);

	// 境界面（0/1 境界）を WrapUV で折り返して4近傍を取得
	float n = SampleHeightSigned(g_PrevTexture, g_PrevSampler, baseUV + float2(0.0f, stride.y));
	float s = SampleHeightSigned(g_PrevTexture, g_PrevSampler, baseUV + float2(0.0f, -stride.y));
	float e = SampleHeightSigned(g_PrevTexture, g_PrevSampler, baseUV + float2(stride.x, 0.0f));
	float w = SampleHeightSigned(g_PrevTexture, g_PrevSampler, baseUV + float2(-stride.x, 0.0f));

	float laplacian = (n + s + e + w) - 4.0f * prev;

	const float waveSpeedAlpha = 0.25f;
	float value = prev * 2.0f - prevPrev + laplacian * waveSpeedAlpha;

	// 0.5 中心パック（UNORM）を -1..1 へ戻す
	float rawInput = g_InputTexture.Sample(g_InputSampler, baseUV).r;
	float waveInput = rawInput * 2.0f - 1.0f;

	value = (value + waveInput) * 0.992f;
	value = clamp(value, -1.0f, 1.0f);

	return (value * 0.5f + 0.5f).xxxx;
}
