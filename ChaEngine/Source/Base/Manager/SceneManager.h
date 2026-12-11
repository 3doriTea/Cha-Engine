#pragma once
#include "../Core/IScene.h"
#include "IGameLoopCallable.h"
#include "../Core/GameObject.h"
#include "../Core/SystemRegistry.h"
#include "IManager.h"
#include "../Core/ComponentPool/View.h"
#include <tuple>
#include <utility>
#include <functional>
#include <memory>

namespace cha
{
	class IScene;

	/// @brief シーンを管理するやつ
	class SceneManager : public IGameLoopCallable, public IManager
	{
	  public:
		/// @brief コンストラクタ
		SceneManager();
		/// @brief デストラクタ
		~SceneManager();

		// シーン切り替え
		// 引数なしのシーンにも、引数ありのシーンにも対応
		template <typename T, typename... Args>
		inline void Move(
		    Args&&... _args)
		{
			if (pMakeNextSceneFactory_)
			{
				VCU_ASSERT(false && "既にシーン遷移予定が入っている");
				return;
			}

			pMakeNextSceneFactory_ = std::make_unique<std::function<void()>>(
			    [this, args = std::make_tuple(std::forward<Args>(_args)...)]() mutable
			    {
				    pCurrentScene_ = std::apply(
				        [](auto&&... values)
				        {
					        return std::make_unique<T>(std::forward<decltype(values)>(values)...);
				        },
				        std::move(args));
			    });
		}

		/// @brief 現在のシーンをクリアする
		inline void Clear()
		{
			if (pCurrentScene_)
			{
				pCurrentScene_->End();
				pCurrentScene_.reset();
			}
		}

		/// @brief 現在のシーンの参照を取得
		/// @return 現在のシーンの参照
		cha::SceneBase& GetCurrentScene();

		/// @brief シーン内からゲームオブジェクトの実体を参照する
		/// @tparam T 指定の型
		/// @param _gameObject ゲームオブジェクト
		/// @return 実体の参照
		template <typename T>
		inline T& FindObject(
		    const GameObject _gameObject)
		{
			return pCurrentScene_->RefGameObjectCollection().template At<T>(_gameObject);
		}

		/// @brief シーン内のゲームオブジェクトが持つコンポーネントの参照を見つける
		/// @tparam T コンポーネントの型
		/// @param _gameObject ゲームオブジェクト
		/// @return コンポーネントのポインタ / 見つからなければnullptr
		template <std::derived_from<IComponent> T>
		inline T* FindComponent(
		    const GameObject _gameObject)
		{
			return pCurrentScene_->RefGameObjectCollection().template FindComponent<T>(_gameObject);
		}

		/// @brief シーン内から指定のコンポーネントのビューを取得する
		/// @tparam ...ComponentsT 指定コンポーネント(複数)
		/// @return ビュー
		template <typename... ComponentsT> inline View<ComponentsT...> GetView()
		{
			return pCurrentScene_->RefGameObjectCollection().template GetView<ComponentsT...>();
		}

		/// @brief 指定の型のシステムオブジェクトを取得する
		/// @tparam T 指定のシステムオブジェクトの型
		/// @return 指定のシステムオブジェクトの参照
		template <typename T> inline T& GetSystemObject()
		{
			return pCurrentScene_->RefGameObjectCollection().template At<T>(SystemRegistry::GetSystemIndex<T>());
		}

		/// @brief 指定Idのゲームオブジェクトを作る
		/// @param _id 指定Id
		/// @return ゲームオブジェクト
		GameObject MakeGameObject(const uint64_t _id);

		/// @brief 次のシーンが予約されているか
		/// @return 予約されている true / false
		inline bool HasNextScene() const
		{
			return !!pMakeNextSceneFactory_;
		}

		/// @brief シーン内の指定のゲームオブジェクトを削除する
		/// @param _gameObject ゲームオブジェクト
		void DestroyAt(const GameObject _gameObject);

	  private:
		/// @brief 更新処理
		/// @return 更新処理を行った true / false
		bool Update() override;
		/// @brief 遅延更新処理
		/// @return 遅延更新処理を行った true / false
		bool LateUpdate() override;
		/// @brief 描画処理
		/// @param _isShadowing 影の描画を行うか true / false
		/// @return 描画を行った true / false
		bool Draw(const bool _isShadowing) override;
		/// @brief 更新後の廃棄と追加処理
		/// @return 正しく処理できた true / false
		bool Refresh() override;

	  private:
		std::unique_ptr<IScene> pCurrentScene_{};                         ///< 現在のシーン
		std::unique_ptr<std::function<void()>> pMakeNextSceneFactory_{};  ///< 次に遷移予定のシーン
	};
}  // namespace cha