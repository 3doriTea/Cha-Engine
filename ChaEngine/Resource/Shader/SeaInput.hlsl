#include "Camera.hlsli"
#include "Material/SeaMaterial.hlsli"
#include "Vertex/ModelVertex.hlsli"
#include "Material/SeaCameraMaterial.hlsli"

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
	// ワールド単位の海面サイズ（0除算防止）
	const float2 worldSize = max(
		SeaMaterial_MeshWorldSizeX_MeshWorldSizeY_MeshWorldSizeZ_MeshResolution.xz,
		float2(1.0f, 1.0f));

	// RT の uv (0..1) を [0, worldSize) のワールド XZ へ対応付け
	float2 pixelXZ = frac(input.uv) * worldSize;
	float2 sourceXZ = SeaMaterial_PosX_PosY_PosZ.xz;

	// 周期境界（トーラス）上の最短符号付き差分
	float2 deltaXZ = pixelXZ - sourceXZ;
	deltaXZ -= worldSize * round(deltaXZ / worldSize);

	// 海面基準高さとの差（Y を波源高さとして渡している前提。海面高さ定数があればそちらへ差し替え）
	const float seaLevelY = SeaCamera_SeaLevel_MaxDistance_PadX_PadY.x;
	float deltaY = seaLevelY - SeaMaterial_PosX_PosY_PosZ.y;

	float dist3D = length(float3(deltaXZ.x, deltaY, deltaXZ.y));

	float velocity = SeaMaterial_Velocity_Radius.x;
	float radius = max(SeaMaterial_Velocity_Radius.y, 0.001f);

	// 境界（dist3D == radius）で 0 に収束する減衰
	float falloff = saturate(1.0f - (dist3D / radius));
	float signedAmp = falloff * falloff * velocity;

	// 加算ブレンド（BlendStateType_Additive）前提：0 中心の符号付き値をそのまま加算
	return float4(signedAmp, signedAmp, signedAmp, 1.0f);
}
