#pragma once
#include <Game/Game.h>

namespace UI
{
	/// @brief 画像表示オブジェクトのデータ
	struct ImageData
	{
		/// @brief コンストラクタ
		/// @param _imageFile 画像ファイルパス
		ImageData(
		    const std::string_view _imageFile) :
		    texture{ _imageFile }
		{
		}

		Resource<ResourceType::Shader> simpleShader  ///< シェーダ
		    { "Shader/SimpleSqure.hlsl",
			  RasterizerConfig{ .cullMode = D3D11_CULL_BACK, .frontCounterClockwise = false } };
		Resource<ResourceType::Surface> triangleSuraface{};  ///< 画像用サーフェイス
		Resource<ResourceType::Texture> texture;             ///< テクスチャ
	};

	/// @brief 画像表示オブジェクト
	struct Image : ObjectBase<ImageData>
	{
		using ObjectBase<ImageData>::ObjectBase;

		/// @brief 開始処理
		void Start() override;
		/// @brief 描画処理
		void Draw() override;
	};
}  // namespace UI
