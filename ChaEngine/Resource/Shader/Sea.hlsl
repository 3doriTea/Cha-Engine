#include "Camera.hlsli"
#include "Transform.hlsli"
#include "Material/ModelMaterial.hlsli"
#include "Material/FogMaterial.hlsli"
#include "ModelTransform.hlsli"
#include "Vertex/ModelVertex.hlsli"

// テクスチャ
Texture2D g_Texture : register(t0);
SamplerState g_Sampler : register(s0);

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

// Sea.hlsl（一時的に素通し）
float4 PS(VSOutput input) : SV_Target0
{
	float3 c = g_Texture.Sample(g_Sampler, input.uv).rgb;
	return float4(c, 1.0f);
}
