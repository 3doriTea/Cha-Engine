#pragma once
#include <Game/Game.h>

/// @brief エフェクトを再生するオブジェクトのデータ
struct EffectObjectData
{
	EffectObjectData(const fs::path& _effectFilePath);
	EffectObjectData(const fs::path& _effectFilePath, const Vec3& _position);
	EffectObjectData(const fs::path& _effectFilePath, const Vec3& _position, const Quaternion& _rotate);
	EffectObjectData(const fs::path& _effectFilePath, const GameObject& _parent);

	Resource<Effect> effect{};               ///< エフェクトのリソース
	Component<Transform> transform{};        ///< エフェクトの位置や姿勢、大きさなどを制御する
	Component<EffectPlayer> effectPlayer{};  ///< エフェクト再生に使うコンポーネント
};

/// @brief エフェクトを再生するオブジェクト
struct EffectObject : ObjectBase<EffectObjectData>
{
	using ObjectBase<EffectObjectData>::ObjectBase;
	void Update() override;
	void Start() override;
	/// @brief エフェクトを再生する
	void Play();
	void OnDestroy() override;
	/// @brief エフェクトの再生を停止
	void Stop();
};

/// @brief 一度だけ再生されて、その後破棄されるエフェクトオブジェクト
struct OnceEffectObject : EffectObject
{
	using EffectObject::EffectObject;
	void Start() override;
	void Update() override;
};

/// @brief 親のTransformが破棄されると、一緒に破棄されるエフェクトオブジェクト
struct AttachedLoopEffectObject : EffectObject
{
	using EffectObject::EffectObject;
	void Start() override;
	void Update() override;
};