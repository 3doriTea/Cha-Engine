// 海のマテリアル
cbuffer SeaMaterial : register(b7)
{
    float4 SeaMaterial_PosX_PosY_PosZ; // 波の元
    float4 SeaMaterial_Velocity_Radius; // 波の強さと半径
    float4 SeaMaterial_SimSizeX_SimSizeY;  // 書き込むテクスチャのサイズ
    float4 SeaMaterial_MeshWorldSizeX_MeshWorldSizeY_MeshWorldSizeZ_MeshResolution;  // ワールド座標での面のサイズxyzと面内の1辺あたりの頂点数
};