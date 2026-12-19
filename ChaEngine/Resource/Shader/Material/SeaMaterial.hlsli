// 海のマテリアル
cbuffer SeaMaterial : register(b7)
{
    float4 SeaMaterial_PosX_PosY_PosZ; // 波の元
    float4 SeaMaterial_Velocity_Radius; // 波の強さと半径
};