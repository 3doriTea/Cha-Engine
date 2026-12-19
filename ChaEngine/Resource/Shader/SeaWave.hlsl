#include "Camera.hlsli"
#include "Transform.hlsli"
#include "Material/ModelMaterial.hlsli"
#include "Material/FogMaterial.hlsli"
#include "ModelTransform.hlsli"
#include "Vertex/ModelVertex.hlsli"
#include "Material/SeaMaterial.hlsli"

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

float SampleHeightFloat(Texture2D tex, SamplerState samp, float2 uv)
{
	return tex.Sample(samp, WrapUV(uv)).r;
}

float4 PS(VSOutput input) : SV_Target0
{
	// SeaMaterial からテクスチャ/シミュレーションサイズを取得（0除算防止）
	const float2 texSize = max(SeaMaterial_SimSizeX_SimSizeY.xy, float2(1.0f, 1.0f));
	const float2 stride = 1.0f / texSize;

	float2 baseUV = WrapUV(input.uv);

	float prev = SampleHeightFloat(g_PrevTexture, g_PrevSampler, baseUV);
	float prevPrev = SampleHeightFloat(g_PrevPrevTexture, g_PrevPrevSampler, baseUV);

	// 境界面（0/1 境界）を WrapUV で折り返して4近傍を取得
	float n = SampleHeightFloat(g_PrevTexture, g_PrevSampler, baseUV + float2(0.0f, stride.y));
	float s = SampleHeightFloat(g_PrevTexture, g_PrevSampler, baseUV + float2(0.0f, -stride.y));
	float e = SampleHeightFloat(g_PrevTexture, g_PrevSampler, baseUV + float2(stride.x, 0.0f));
	float w = SampleHeightFloat(g_PrevTexture, g_PrevSampler, baseUV + float2(-stride.x, 0.0f));

	float laplacian = (n + s + e + w) - 4.0f * prev;

	const float waveSpeedAlpha = 0.25f;
	float value = prev * 2.0f - prevPrev + laplacian * waveSpeedAlpha;

	// FLOAT RT（Additive 描画済み）の符号付き入力をそのまま加算
	float waveInput = g_InputTexture.Sample(g_InputSampler, baseUV).r;

	value = (value + waveInput) * 0.992f;
	value = clamp(value, -1.0f, 1.0f);

	return float4(value, value, value, 1.0f);
}
