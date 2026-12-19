// 視錐台投影用パラメータ
cbuffer SeaCameraCB : register(b9)
{
    row_major float4x4 SeaCamera_InvViewProjection;
    float4 SeaCamera_SeaLevel_MaxDistance_PadX_PadY; // 海面の基準 Y, 投影上限距離
};
