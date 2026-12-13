#pragma once
#include <Game/Game.h>

struct NoteTextData
{
	Resource<Font> font{ FontLoadConfig{}
		.WithFile("Font/NotoSansMonoCJK/NotoSansMonoCJKjp-Regular.otf")
		.WithFamilyName(L"Noto Sans Mono CJK JP")
		.WithFontSize(32)
		.WithFontAlignment(FontAlignment_TopLeft) };

	Component<UITransform> transform{ Vec2{ 0, 0 }, Vec2{ 600, 300 } };
	Component<UIText> text{ font, Color::FromWebCode(0x000000) };

};

struct NoteText : ObjectBase<NoteTextData>
{
	/// @brief 開始処理
	void Start() override;
	
	/// @brief 更新処理
	void Update() override;

	/// @brief テキスト設定する
	/// @param _content 内容
	void SetText(const std::string_view _content);
};
