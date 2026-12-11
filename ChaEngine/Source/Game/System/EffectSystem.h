#pragma once

#include <Base/Base.h>

/// @brief エフェクトの再生に必要なリソース
struct EffectResource
{
	fs::path filePath{};
	Effekseer::EffectRef ref{ nullptr };
};

/// @brief エフェクトを登録するレジストリ
struct EffectRegistry : public ResourceRegistryBase<EffectResource>
{
  public:
	EffectRegistry();
	~EffectRegistry() = default;

	bool TryLoad(fs::path&& _file, EffectResource& _out) override;
};

/// @brief エフェクトの再生を管理するシステム
struct EffectSystem : SystemObjectBase<EffectSystem>
{
	void Start() override;
	void Update() override;
	void Draw();
	/// @brief エフェクトを再生
	/// @param _resource 再生に使うエフェクトのリソース
	/// @return エフェクトの参照
	Effekseer::EffectRef Play(cha::Resource<ResourceType::Effect>& _resource);

  private:
	EffekseerRendererDX11::RendererRef rendererRef_;  ///< 描画オブジェクトの参照
	Effekseer::ManagerRef managerRef_;                ///< エフェクトのマネージャーの参照
};

template <> struct ResourceTraits<ResourceType::Effect>
{
	using DataT       = EffectResource;
	using RegistryT   = EffectRegistry;
	using LoadConfigT = fs::path;
};