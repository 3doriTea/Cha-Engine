#pragma once
#include <cstddef>
#include <type_traits>

struct Canvas;
struct EntitySystem;
struct ItemSystem;
struct TerrainSystem;
struct TutorialSystem;
struct AbstructInputSystem;
struct AnimationSystem;
struct CameraSystem;
struct CursorSystem;
struct ImGuiRenderingSystem;
struct DiscordSystem;
struct EffectSystem;
struct IMESystem;
struct InputSystem;
struct OBBRenderSystem;
struct PadInputSystem;
struct PhysicsSystem;
struct RaycastSystem;
struct ShaderCompiler;
struct ShaderTimeSystem;
struct TranslationSystem;
struct UIRaycasterSystem;
struct UISystem;
struct UITranslationSystem;
struct YzMassSystem;
struct GroundSystem;
struct CharacterSystem;
struct ClipboardSystem;
struct NullObjectSystem;

namespace cha
{
	/// @brief すべてのシステムオブジェクトの型を登録するリスト
	/// @tparam ...Ts システムオブジェクトの型
	template <typename... Ts> struct SystemList
	{
		static constexpr size_t COUNT = sizeof...(Ts);  ///< システムオブジェクトの総数

		/// @brief 指定のシステムオブジェクトのインデックス
		/// @tparam T 指定のシステムオブジェクトの型
		/// @return インデックス(見つからなければ総数)
		template <typename T> static constexpr size_t IndexOf()
		{
			constexpr bool MATCHES[] = { std::is_same_v<T, Ts>... };
			for (size_t i = 0; i < COUNT; i++)
			{
				if (MATCHES[i])
				{
					return i;
				}
			}
			return COUNT;  // 見つからない
		}

		/// @brief 指定のシステムオブジェクトが登録されているかを確認
		/// @tparam T 指定のシステムオブジェクトの型
		/// @return 登録されている true / false
		template <typename T> static constexpr bool Contains()
		{
			return IndexOf<T>() < COUNT;
		}
	};

	/// @brief ここにシステムを列挙する。NullObjectSystem は最後
	using AllSystems = SystemList<
	    Canvas,
	    EntitySystem,
	    ItemSystem,
	    TerrainSystem,
	    TutorialSystem,
	    AbstructInputSystem,
	    AnimationSystem,
	    CameraSystem,
	    CursorSystem,
	    ImGuiRenderingSystem,
	    DiscordSystem,
	    EffectSystem,
	    IMESystem,
	    InputSystem,
	    OBBRenderSystem,
	    PadInputSystem,
	    PhysicsSystem,
	    RaycastSystem,
	    ShaderCompiler,
	    ShaderTimeSystem,
	    TranslationSystem,
	    UIRaycasterSystem,
	    UISystem,
	    UITranslationSystem,
	    YzMassSystem,
	    GroundSystem,
	    CharacterSystem,
		ClipboardSystem,
	    NullObjectSystem>;
}  // namespace cha