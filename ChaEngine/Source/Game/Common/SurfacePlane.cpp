#include "pch\pch.h"
#include "SurfacePlane.h"

SurfacePlane::SurfacePlane(Resource<Surface>& _surface) :
	surface_{ _surface }
{
}

void SurfacePlane::SetHeight(const Vec2Int _index, const float _height)
{
	Vec2Int safeIndex =
	{
		std::clamp(_index.x, 0, static_cast<int32_t>(resolution_)),
		std::clamp(_index.y, 0, static_cast<int32_t>(resolution_)),
	};

	heightMap_[safeIndex.y][safeIndex.x] = _height * (UINT16_MAX / scale_.y);
}

void SurfacePlane::SetHeight(const float _height)
{
	offsetHeight = _height;
}

float SurfacePlane::GetHeight(const Vec2Int _position)
{
    return 0.0f;
}

void SurfacePlane::Regenerate()
{
	heightMap_ = std::vector<std::vector<uint16_t>>(resolution_, std::vector<uint16_t>(resolution_, 0U));
	// 地形のサーフェースを作成
	ManagerRegistry::Ref<Dx11Manager>().Ref([this](const ComPtr<ID3D11Device>& _pDevice)
	{
		using Vertex = ModelVertex;

		// 横頂点の総数
		const uint32_t n = resolution_;

#pragma region 頂点作成
		std::vector<Vertex> vertices(n * n);

		float dx = scale_.x / (n - 1);
		float dz = scale_.z / (n - 1);

		for (uint32_t z = 0; z < n; z++)
		{
			for (uint32_t x = 0; x < n; x++)
			{
				uint32_t index = z * n + x;

				// 中心が原点になるように引くオフセット
				const Vec2 HALF_OFFSET{ scale_ * 0.0f/*0.5f*/ };

				// 座標を計算
				Vec3 position{};

				// xz座標を求める
				position.x = x * dx - HALF_OFFSET.x;
				position.z = z * dz - HALF_OFFSET.y;

				// TODO: パーリンノイズで高さを取得
				position.y = heightMap_[z][x] * (scale_.y / UINT16_MAX);

				position.y -= offsetHeight;

				// 座標系の座標分ずらす
				//position += transform.WorldPosition();

				vertices[index].position = position;

				// UVを計算
				vertices[index].uv = Vec2{ float(x) / (n - 1), float(z) / (n - 1) };

				// 法線を計算
				vertices[index].normal = Vec3::Up();  // 後に計算
			}
		}
#pragma endregion

#pragma region インデックス作成
		// 1セルあたり三角形2枚のため6インデックス
		std::vector<uint32_t> indices((n - 1) * (n - 1) * 6);

		int indicesCount = 0;
		for (uint32_t z = 0; z < n - 1; z++)
		{
			for (uint32_t x = 0; x < n - 1; x++)
			{
				// 四角形を構成する4つの頂点インデックス
				uint32_t topLeft = z * n + x;
				uint32_t topRight = z * n + (x + 1);
				uint32_t bottomLeft = (z + 1) * n + x;
				uint32_t bottomRight = (z + 1) * n + (x + 1);

				// 三角形1(時計回り: 左上 -> 右上 -> 左下)
				indices[indicesCount++] = topLeft;
				indices[indicesCount++] = topRight;
				indices[indicesCount++] = bottomLeft;

				// 三角形2(時計回り: 右上 -> 右下 -> 左下)
				indices[indicesCount++] = topRight;
				indices[indicesCount++] = bottomRight;
				indices[indicesCount++] = bottomLeft;
			}
		}
#pragma endregion

#pragma region 法線を整備
		// 全三角形を巡回して、各頂点に面法線を加算していく
		for (size_t i = 0; i < indices.size(); i += 3)
		{
			uint32_t i0 = indices[i];
			uint32_t i1 = indices[i + 1];
			uint32_t i2 = indices[i + 2];

			Vec3 v0 = vertices[i0].position.v;
			Vec3 v1 = vertices[i1].position.v;
			Vec3 v2 = vertices[i2].position.v;

			// 三角形を形成する2つのベクトルを計算
			Vec3 edge1 = v1 - v0;
			Vec3 edge2 = v2 - v0;

			// 外積によって面法線を求める
			Vec3 faceNormal = DirectX::XMVector3Cross(edge1, edge2);

			// 頂点に法線を蓄積
			Vec3 n0 = Vec3{ vertices[i0].normal.v } + faceNormal;
			Vec3 n1 = Vec3{ vertices[i1].normal.v } + faceNormal;
			Vec3 n2 = Vec3{ vertices[i2].normal.v } + faceNormal;

			vertices[i0].normal = n0;
			vertices[i1].normal = n1;
			vertices[i2].normal = n2;
		}

		// 最後にすべての頂点法線を正規化
		for (uint32_t i = 0; i < n * n; i++)
		{
			Vec3 normal = vertices[i].normal.v;
			normal = DirectX::XMVector3Normalize(normal);
			vertices[i].normal = normal;
		}
#pragma endregion

#pragma region 頂点バッファ作成
		const D3D11_BUFFER_DESC VERTEX_BUFFER_DESC
		{
			.ByteWidth = static_cast<UINT>(vertices.size() * sizeof(Vertex)),
			.Usage = D3D11_USAGE_DEFAULT,
			.BindFlags = D3D11_BIND_VERTEX_BUFFER,
			.CPUAccessFlags = NULL,
			.MiscFlags = NULL,
			.StructureByteStride = 0,
		};

		ComPtr<ID3D11Buffer> pVertexBuffer{};

		const D3D11_SUBRESOURCE_DATA INITIALIZE_DATA_VERTEX
		{
			.pSysMem = vertices.data(),
			.SysMemPitch = static_cast<UINT>(vertices.size() * sizeof(Vertex)),
			.SysMemSlicePitch = 0,
		};

		_pDevice->CreateBuffer(&VERTEX_BUFFER_DESC, &INITIALIZE_DATA_VERTEX, pVertexBuffer.GetAddressOf());
#pragma endregion

#pragma region インデックスバッファ作成

		const D3D11_BUFFER_DESC INDEX_BUFFER_DESC
		{
			.ByteWidth = static_cast<UINT>(indices.size() * sizeof(uint32_t)),
			.Usage = D3D11_USAGE_DEFAULT,
			.BindFlags = D3D11_BIND_INDEX_BUFFER,
			.CPUAccessFlags = NULL,
			.MiscFlags = NULL,
			.StructureByteStride = 0,
		};

		ComPtr<ID3D11Buffer> pIndexBuffer{};

		const D3D11_SUBRESOURCE_DATA INITIALIZE_DATA_INDEX
		{
			.pSysMem = indices.data(),
			.SysMemPitch = static_cast<UINT>(indices.size() * sizeof(uint32_t)),
			.SysMemSlicePitch = 0,
		};

		_pDevice->CreateBuffer(&INDEX_BUFFER_DESC, &INITIALIZE_DATA_INDEX, pIndexBuffer.GetAddressOf());
#pragma endregion

		SurfaceResource surface
		{
			.pVertexBuffer = pVertexBuffer,
			.pIndexBuffer = pIndexBuffer,
			.size = static_cast<UINT>(sizeof(Vertex)),
			.offset = 0,
			.vertexCount = static_cast<UINT>(vertices.size()),
			.indexCount = static_cast<UINT>(indices.size()),
			.toplogy = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST,
		};

		surface_ = { std::move(surface) };
	});
}
