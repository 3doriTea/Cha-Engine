#pragma once
#include <Base/Base.h>
#include "../Core/Resource.h"

namespace cha
{
	class Dx11Manager;

	/// @brief 反射の管理
	class ReflectionRenderManager : public IManager
	{
	public:
		ReflectionRenderManager(Dx11Manager& _dx11Manager);
		~ReflectionRenderManager() = default;

		/// @brief 反射描画の開始
		/// @return
		bool BeginRender();
		/// @brief 反射描画の終了
		/// @return 
		bool EndRender();

		/// @brief 反射テクスチャを取得する
		/// @return 反射テクスチャ
		Resource<ResourceType::TextureWritable>& GetTexture() { return textureRefl; }

		/// @brief カメラ情報を更新する
		/// @param _cameraPosition カメラのワールド座標
		/// @param _cameraViewMatrix カメラのビュー行列
		/// @param _cameraFOV カメラの視野角
		/// @param _cameraNearClipDistance カメラのニアクリッピング平面までの距離
		/// @param _cameraFarClipDistance カメラのファークリッピング平面までの距離
		void UpdateCamera(
			const Vec3 _cameraPosition,
			const Mat4x4& _cameraViewMatrix,
			const float _cameraFOV,
			const float _cameraNearClipDistance,
			const float _cameraFarClipDistance)
		{
			cameraPosition = _cameraPosition;
			cameraViewMatrix = _cameraViewMatrix;
			cameraFOV = _cameraFOV;
			cameraNearClipDistance = _cameraNearClipDistance;
			cameraFarClipDistance = _cameraFarClipDistance;
		}

		/// @brief 反射面の高さを取得する
		/// @return 反射面の高さ(ワールド)
		float GetReflectionHeight() const { return height; }
		/// @brief 反射面の高さを設定する
		/// @param _height 反射面の高さ(ワールド)
		void SetReflectionHeight(const float _height) { height = _height; }

		bool IsReflectionRenderering() const {
			return isReflectionRenderering_
				;
		}

	private:
		Resource<ResourceType::Material> materialRefl{};    ///< 反射カメラマテリアル
		Resource<ResourceType::Material> cameraMaterial{};    ///< カメラマテリアル
		Resource<ResourceType::TextureWritable> textureRefl{ TextureWritableLoadConfig{ Vec2Int{ 256, 256 } } };       ///< 出力
		Resource<ResourceType::TextureWritable> textureReflDepth{ TextureWritableLoadConfig{ Vec2Int{ 256, 256 }, DEFAULT_SAMPER_DESC_WRITABLE, TextureWritableType_DepthBuffer } };       ///< 出力

		float height{};  ///< 反射面の高さ (水面とかね)

		Vec3 cameraPosition{};  ///< カメラの座標

		Mat4x4 cameraViewMatrix{};  ///< カメラのビュー行列
		float cameraFOV{};  ///< カメラの視野角
		float cameraNearClipDistance{};  ///< カメラのニアークリッピング平面までの距離
		float cameraFarClipDistance{};  ///< カメラのファークリッピング平面までの距離

		bool isReflectionRenderering_{};  ///< 反射の描画中か true / false

		Dx11Manager& dx11Manager_;
	};
}  // namespace cha
