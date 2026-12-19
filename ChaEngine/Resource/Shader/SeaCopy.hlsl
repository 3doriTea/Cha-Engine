Texture2D g_Texture : register(t0);
SamplerState g_Sampler : register(s0);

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
	uint width = 0;
	uint height = 0;
	g_Texture.GetDimensions(width, height);

	// SV_Position 基準の整数座標で 1:1 コピー（補間・半画素ズレを防止）
	int3 coords = int3(
		clamp(int(input.pos.x), 0, max(int(width) - 1, 0)),
		clamp(int(input.pos.y), 0, max(int(height) - 1, 0)),
		0);

	return g_Texture.Load(coords);
}
