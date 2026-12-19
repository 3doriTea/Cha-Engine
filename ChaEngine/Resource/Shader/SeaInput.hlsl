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
	// シミュレーション空間サイズ（0除算防止）
	const float2 seaSize = max(SeaMaterial_SimSizeX_SimSizeY.xy, float2(1e-4f, 1e-4f));

	// 海面基準高さ（別定数で管理している場合はそちらへ差し替え）
	const float seaY = 0.0f;

	// ComputeWaveUV と同じ基準（origin = (0, 0) 前提）に折り返す
	float2 p = frac(input.uv) * seaSize;
	float2 s = frac(SeaMaterial_PosX_PosY_PosZ.xz / seaSize) * seaSize;

	// XZ は周期折り返しを考慮した最短距離、Y は海面との高低差を保持
	float2 deltaXZ = abs(p - s);
	deltaXZ = min(deltaXZ, seaSize - deltaXZ);
	float deltaY = seaY - SeaMaterial_PosX_PosY_PosZ.y;

	float dist3D = length(float3(deltaXZ.x, deltaY, deltaXZ.y));

	float velocity = SeaMaterial_Velocity_Radius.x;
	float radius = max(SeaMaterial_Velocity_Radius.y, 0.001f);

	// 3D 距離ベースで減衰（波源が水面から離れるほど弱まる）
	float falloff = saturate(1.0f - (dist3D / radius));
	float signedAmp = falloff * falloff * velocity;

	// UNORM RT で上書き描画する場合（加算ブレンド時は signedAmp を直接出力する構成に合わせる）
	float packed = saturate(signedAmp * 0.5f + 0.5f);
	return float4(packed, packed, packed, 1.0f);
}
