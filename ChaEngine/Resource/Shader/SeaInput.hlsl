#include "Camera.hlsli"
#include "Material/SeaMaterial.hlsli"
#include "Vertex/ModelVertex.hlsli"

#if 1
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
	float3 sourcePos = SeaMaterial_PosX_PosY_PosZ.xyz;
	float velocity = SeaMaterial_Velocity_Radius.x;
	float radius = max(SeaMaterial_Velocity_Radius.y, 0.001f);

	float2 seaSize = float2(100.0f, 100.0f);
	float2 worldXZ = input.uv * seaSize;
	float dist = length(worldXZ - sourcePos.xz);

	// 中心ほど強い滑らかな波源（R8G8B8A8_UNORM 向けに 0..1 へ収める）
	float falloff = saturate(1.0f - (dist / radius));
	float amp = falloff * falloff * saturate(abs(velocity));

	return float4(amp, amp, amp, 1.0f);
}
#else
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

	// 256x256 RTV へ全面描画するならクリップ空間座標をセット
	// ※ ワールド座標は別途定数バッファや頂点属性から渡す設計にするのが安全
	output.pos = float4(input.pos.xy, 0.0f, 1.0f);
	output.worldPos = input.pos.xyz;
	output.normal = normalize(float4(input.normal.xyz, 0.0f));
	output.uv = input.uv;

	return output;
}

float4 PS(VSOutput input) : SV_Target0
{
	float3 sourcePos = SeaMaterial_PosX_PosY_PosZ.xyz;
	float velocity = SeaMaterial_Velicity_Radius.x;
	float radius = SeaMaterial_Velicity_Radius.y;

	// UV (0..1) -> 海面ワールドXZ (0..100)
	float2 worldXZ = input.uv * float2(100.0f, 100.0f);
	float dist = length(worldXZ - sourcePos.xz);
	float mask = (dist < radius) ? 1.0f : 0.0f;

	return float4(velocity * mask, 0.0f, 0.0f, 1.0f);
}
#endif
