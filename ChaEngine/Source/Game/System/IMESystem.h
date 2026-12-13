#pragma once
#include <Game/Game.h>
#include <Base/Manager/IMEManager/IMEInput.h>

#include <memory>
#include <string>

/// @brief IMEを操作するシステムのデータ
struct IMESystemData
{
	/// @brief IME入力の実体(WinMessageManagerへのハンドラ登録を持つ)
	/// @note アドレスが変わらないようshared_ptrで保持(ハンドラがthisを捕捉するため)
	std::shared_ptr<cha::IMEInput> input;
};

/// @brief IMEを操作するシステム
struct IMESystem : SystemObjectBase<IMESystem, IMESystemData>
{
	void Start() override;
	void Update() override;

	/// @brief テキスト入力を開始する(WinMessageManagerにハンドラが登録される)
	/// @note 入力を受けるウィンドウは WinWindowManager のウィンドウハンドルを使う
	/// @param _compPos 変換候補ウィンドウを出すクライアント座標
	void BeginInput(POINT _compPos = { 0, 0 });

	/// @brief テキスト入力を終了する(ハンドラ登録解除)
	void EndInput();

	bool IsInputting();

	/// @brief 変換中(未確定)の文字列
	const std::wstring& GetComposition();

	/// @brief 確定済みの文字列
	const std::wstring& GetText();

	void ClearText();
};