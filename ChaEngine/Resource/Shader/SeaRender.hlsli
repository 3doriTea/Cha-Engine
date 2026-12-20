#include "Material/LightMaterial.hlsli"

// SeaWave.hlsl の出力（FLOAT 符号付き波高テクスチャ・WRAP 前提）
Texture2D g_Texture : register(t0);
SamplerState g_Sampler : register(s0);

// パーリン＋ワーリン合成ノーマルマップ（タンジェント空間 [0,1]・WRAP 前提）
Texture2D g_TextureNormal : register(t1);
SamplerState g_SamplerNormal : register(s1);

// リアルタイム反射 RT（t2 / s2）
Texture2D g_ReflectionTex : register(t2);
SamplerState g_ReflectionSampler : register(s2);

// クリップ空間座標（SV_Position / mul(worldPos, ViewProj)）から反射 UV を計算
float2 ComputeReflectionUV(float4 clipPos, float3 N, float distortStrength)
{
    float2 ndc = clipPos.xy / max(clipPos.w, 1e-4f);

    // DirectX テクスチャ座標系（上が 0）へ変換
    float2 uv = float2(ndc.x * 0.5f + 0.5f, -ndc.y * 0.5f + 0.5f);

    // 波法線の XZ で反射 UV を揺らす（上下反転している場合は N.z の符号を反転）
    uv += N.xz * distortStrength;

    return saturate(uv);
}

// 共通海面ライティング（#30AFFF + Blinn-Phong + 反射合成 + フォグ + 簡易トーンマップ）
float4 ShadeSeaSurface(float3 worldPos, float3 N, float4 clipPos)
{
    const float3 lightDir = normalize(LightMaterial_Direction);
    const float3 L = -lightDir;

    float3 toCam = Camera_Position.xyz - worldPos;
    float camDist = length(toCam);
    float3 V = toCam / max(camDist, 1e-4f);
    float3 H = normalize(L + V);

    // 距離が離れるほど法線ノイズを落ち着かせる（0: 近景, 1: 遠景）
    float farSmooth = smoothstep(80.0f, 700.0f, camDist);

    const float3 seaColor = float3(0x30 / 255.0f, 0xAF / 255.0f, 0xFF / 255.0f); // #30AFFF
    const float ndotl = saturate(dot(N, L));
    const float ndoth = saturate(dot(N, H));

    // 遠方はスペキュラ指数を下げてギラつき・ジャギーを抑制
    float specPower = lerp(128.0f, 16.0f, farSmooth);
    float specStrength = lerp(0.9f, 0.15f, farSmooth);

    float3 diffuse = seaColor * (0.35f + 0.65f * ndotl);
    float3 specular = float3(1.0f, 1.0f, 1.0f) * pow(ndoth, specPower) * specStrength * ndotl;

    // 遠方は反射歪みを抑えて RT のジャギーを軽減
    float distortStrength = lerp(0.04f, 0.004f, farSmooth);
    float2 reflUv = ComputeReflectionUV(clipPos, N, distortStrength);
    float3 reflColor = g_ReflectionTex.Sample(g_ReflectionSampler, reflUv).rgb;

    // ※ seaColor を直接足すと白飛びしやすいので、必要なら控えめな色味寄りに
    reflColor = lerp(reflColor, max(reflColor, seaColor * 0.35f), 0.25f);

    // Schlick フレネル（水面の F0 ≒ 0.02）
    const float f0 = 0.02f;
    float nov = saturate(dot(N, V));
    float fresnel = f0 + (1.0f - f0) * pow(1.0f - nov, 5.0f);

    // 高さ0付近で水銀化しないよう、反射率に上限（0.65）と控えめな下限を設ける
    float reflWeight = clamp(fresnel * 0.85f + 0.05f, 0.05f, 0.65f);

    float3 baseSurface = lerp(diffuse, reflColor, reflWeight) + specular;
    float3 finalColor = baseSurface / (1.0f + baseSurface * 0.25f);

    // 3引数版にもフォグを適用して地平線付近のジャギーを馴染ませる
    finalColor = RenderFog(finalColor, worldPos, Camera_Position);

    return float4(finalColor, 1.0f);
}

// ワールド XZ -> シミュレーション UV（リピート前提）
float2 ComputeWaveUV(float2 worldXZ)
{
    const float2 simOrigin = float2(0.0f, 0.0f);
    const float2 worldSize = max(
        SeaMaterial_MeshWorldSizeX_MeshWorldSizeY_MeshWorldSizeZ_MeshResolution.xz,
        float2(1.0f, 1.0f));
    return (worldXZ - simOrigin) / worldSize;
}

// 頂点変位用の符号付き波高（FLOAT 値をそのまま取得）
float SampleWaveHeightLevel0(float2 waveUv)
{
    return g_Texture.SampleLevel(g_Sampler, waveUv, 0).r;
}

// Reoriented Normal Mapping (RNM) で法線同士を合成
float3 BlendNormalsRNM(float3 n1, float3 n2)
{
    n1 = normalize(n1);
    n2 = normalize(n2);
    float3 t = n1 + float3(0.0f, 0.0f, 1.0f);
    float3 u = n2 * float3(-1.0f, -1.0f, 1.0f);
    return normalize(t * dot(t, u) / max(t.z, 1e-4f) - u);
}

// ワールド XZ 基準でノーマルマップをスクロール＆変換
float3 SampleWorldScrollNormal(float2 worldXZ, float time, float invScale, float2 speed, float strength)
{
    float2 scrollUv = worldXZ * invScale + speed * time;
    float3 n = g_TextureNormal.Sample(g_SamplerNormal, scrollUv).xyz * 2.0f - 1.0f;
    n.xy *= strength;
    n = normalize(n);
    return normalize(float3(n.x, max(n.z, 0.15f), n.y));
}

// 波高テクスチャの中央差分 + スクロール法線から最終法線 N を復元
float3 ComputeSeaNormal(float3 worldPos, float2 waveUv, float waveH, float time, float distFade)
{
    float camDist = length(Camera_Position.xyz - worldPos);
    float farSmooth = smoothstep(150.0f, 700.0f, camDist);

    const float2 texSize = max(SeaMaterial_SimSizeX_SimSizeY.xy, float2(1.0f, 1.0f));
    // 遠方では差分ステップを広げて高周波のちらつきを抑える
    float strideScale = lerp(1.0f, 4.0f, farSmooth);
    float2 stride = (1.0f / texSize) * strideScale;
    float gradGain = 10.0f * distFade * (1.0f - farSmooth * 0.7f);

    float hL = g_Texture.SampleLevel(g_Sampler, waveUv + float2(-stride.x, 0.0f), 0).r;
    float hR = g_Texture.SampleLevel(g_Sampler, waveUv + float2(stride.x, 0.0f), 0).r;
    float hD = g_Texture.SampleLevel(g_Sampler, waveUv + float2(0.0f, -stride.y), 0).r;
    float hU = g_Texture.SampleLevel(g_Sampler, waveUv + float2(0.0f, stride.y), 0).r;

    float3 waveNormal = normalize(float3((hL - hR) * gradGain, 1.0f, (hD - hU) * gradGain));

    float detailFade = lerp(0.55f, 1.0f, distFade) * (1.0f - farSmooth * 0.85f);
    float3 nA = SampleWorldScrollNormal(worldPos.xz, time, 0.08f, float2(0.04f, 0.025f), 1.6f * detailFade);
    float3 nB = SampleWorldScrollNormal(worldPos.xz, time, 0.22f, float2(-0.05f, 0.07f), 1.2f * detailFade);
    float3 nXY = BlendNormalsRNM(float3(nA.x, nA.z, nA.y), float3(nB.x, nB.z, nB.y));
    float3 detailNormal = normalize(float3(nXY.x, nXY.z, nXY.y));

    float waveMask = saturate(abs(waveH) * 4.0f) * distFade;
    float3 N = normalize(lerp(detailNormal, waveNormal, lerp(0.15f, 0.85f, waveMask)));

    // 遠方は上向き法線 (0, 1, 0) へ寄せて地平線のギザギザを消す
    return normalize(lerp(N, float3(0.0f, 1.0f, 0.0f), farSmooth * 0.85f));
}

// 共通海面ライティング（#30AFFF + Blinn-Phong + 簡易トーンマップ）
float4 ShadeSeaSurface(float3 worldPos, float3 N)
{
    const float3 lightDir = normalize(float3(0.25f, -1.0f, 0.15f));
    const float3 L = -lightDir;

    float3 V = normalize(Camera_Position.xyz - worldPos);
    float3 H = normalize(L + V);

    const float3 seaColor = float3(0x30 / 255.0f, 0xAF / 255.0f, 0xFF / 255.0f); // #30AFFF
    const float ndotl = saturate(dot(N, L));
    const float ndoth = saturate(dot(N, H));

    float3 diffuse = seaColor * (0.25f + 0.75f * ndotl);
    float3 specular = float3(1.0f, 1.0f, 1.0f) * pow(ndoth, 128.0f) * 0.9f * ndotl;
    float3 finalColor = diffuse + specular;

    finalColor = finalColor / (1.0f + finalColor * 0.25f);
    //finalColor = RenderFog(finalColor, worldPos, Camera_Position);
    return float4(finalColor, 1.0f);
}