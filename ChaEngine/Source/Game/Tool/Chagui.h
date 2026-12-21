#pragma once
#include <Game/Game.h>


/// @brief 茶食い (Cha GUI)
namespace Chagui
{
	/// @brief GUI要素
	class GUIElement
	{
	public:
		GUIElement() = default;
		virtual ~GUIElement() = default;

		virtual void Update(float deltaTime);
		virtual void Render();

		virtual void OnMouseEnter();
		virtual void OnMouseLeave();
		virtual void OnMouseDown();
		virtual void OnMouseUp();
	};

	/// @brief GUIボタン
	class GUIButton : public GUIElement
	{
	};

	/// @brief 茶食い (Cha GUI)
	class Chagui
	{
	public:
		/// @brief ちゃぐいファイルを読み込む
		/// @param _filePath ファイルパス
		/// @return ちゃぐいインスタンス
		static Chagui Load(const fs::path& _filePath);
	
		
	
	private:
		Chagui(const fs::path& _filePath);
		~Chagui() = default;
	};
}