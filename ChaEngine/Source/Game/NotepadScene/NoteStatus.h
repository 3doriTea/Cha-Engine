#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>
#include <Game/Game.h>
#include "NoteStatusChangedCallback.h"

struct NoteStatusData
{
	uint32_t count{};  ///< 行内の文字番号
	uint32_t line{};   ///< 行番号
	uint32_t index{};  ///< 総文字インデックス

	uint32_t scroll{};         ///< 表示用スクロール
	uint32_t selectedBegin{};  ///< 選択の開始（総文字インデックス）
	uint32_t selectedCount{};  ///< 選択の文字数

	std::string content{};  ///< テキストの内容
	std::vector<std::tuple<std::string_view, uint32_t, uint32_t>> plane{};  ///< (文字, バイト開始位置, バイト長)
	std::vector<std::vector<std::string_view>> lines{};  ///< 行ごとの文字配列
	std::vector<uint32_t> countsInLine{};  ///< 各行の文字数

	std::vector<uint32_t> widthsInLine{};  ///< 各行の表示幅合計（半角=1, 全角/日本語=2）

	bool isSelect{ false };  ///< 選択範囲が存在するか（selectedCount > 0）
};

struct NoteStatus : ObjectBase<NoteStatusData>
{
	/// @brief テキスト変更時のコールバックを登録する
	/// @param _callback 登録するコールバック関数
	/// @return 解除時に使うコールバックID
	CallbackId AddOnContentChanged(ContentChangedCallback _callback);

	/// @brief カーソル変更時のコールバックを登録する
	/// @param _callback 登録するコールバック関数
	/// @return 解除時に使うコールバックID
	CallbackId AddOnCursorChanged(CursorChangedCallback _callback);

	/// @brief 指定したIDのテキスト変更コールバックを解除する
	/// @param _id 解除するコールバックID
	/// @return 解除できたら true
	bool RemoveOnContentChanged(const CallbackId _id);

	/// @brief 指定したIDのカーソル変更コールバックを解除する
	/// @param _id 解除するコールバックID
	/// @return 解除できたら true
	bool RemoveOnCursorChanged(const CallbackId _id);

	/// @brief 登録済みのテキスト変更コールバックをすべて解除する
	void ClearOnContentChanged();

	/// @brief 登録済みのカーソル変更コールバックをすべて解除する
	void ClearOnCursorChanged();

	/// @brief 次のカーソル移動時に選択を拡張するか（Shift 押下状態など）を設定する
	/// @param _extend 拡張するなら true
	void SetSelectExtend(const bool _extend);

	/// @brief 現在の選択範囲を解除する
	void ClearSelection();

	/// @brief カーソル直前の1文字を削除する（選択中なら選択範囲を削除）
	void Backspace();

	/// @brief カーソル位置の1文字を削除する（選択中なら選択範囲を削除）
	void DeleteForward();

	/// @brief ノートの内容を設定し、行・文字キャッシュを更新する
	/// @param _content ノートの内容
	void SetContent(const std::string_view _content);

	/// @brief 指定した総文字インデックスの位置に UTF-8 文字列を挿入する
	/// @param _charIndex 挿入先の総文字インデックス
	/// @param _utf8Text 挿入する UTF-8 文字列
	/// @return 挿入後のカーソル位置（総文字インデックス）
	uint32_t InsertTextAt(const uint32_t _charIndex, const std::string_view _utf8Text);

	/// @brief 現在のカーソル位置に UTF-8 文字列を挿入する（選択範囲があれば先に削除）
	/// @param _utf8Text 挿入する UTF-8 文字列
	void InsertTextAtCursor(const std::string_view _utf8Text);

	/// @brief 指定した文字範囲 [begin, begin + count) を削除する
	/// @param _beginChar 削除開始の総文字インデックス
	/// @param _charCount 削除する文字数
	void EraseRange(const uint32_t _beginChar, const uint32_t _charCount);

	/// @brief カーソルを1文字上へ移動する
	void MoveUp();

	/// @brief カーソルを1文字下へ移動する
	void MoveDown();

	/// @brief カーソルを1文字左へ移動する
	void MoveLeft();

	/// @brief カーソルを1文字右へ移動する
	void MoveRight();

	/// @brief カーソルを現在の行の先頭（0文字目）へ移動する
	void MoveLineHome();

	/// @brief カーソルを現在の行の末尾へ移動する
	void MoveLineEnd();

	/// @brief カーソルをドキュメント全体の先頭（0文字目）へ移動する
	void MoveDocumentStart();

	/// @brief カーソルをドキュメント全体の末尾へ移動する
	void MoveDocumentEnd();

	/// @brief ドキュメント全体の文字を選択範囲に設定する
	void SelectAll();

	/// @brief カーソル（総文字インデックス）を更新し、行番号・行内文字番号も同期する
	/// @param _index 総文字インデックス
	void SetCursorIndex(const uint32_t _index);

	/// @brief 総文字インデックスから行番号へ変換する
	uint32_t ConvertToLine(const uint32_t _index) const;

	/// @brief 総文字インデックスから行内の文字番号へ変換する
	uint32_t ConvertToCount(const uint32_t _index) const;

	/// @brief 行番号と行内の文字番号から総文字インデックスへ変換する
	uint32_t ConvertToIndex(const uint32_t _line, const uint32_t _count) const;

	/// @brief 指定行の部分文字列を取得する
	std::string GetLineSubString(const uint32_t _line, const uint32_t _startChar, const uint32_t _charCount) const;

	/// @brief 現在のカーソル位置に改行（`\n`）を挿入する（選択中なら選択範囲を置換）
	void InsertNewLineAtCursor();

	/// @brief 現在の選択範囲の文字列を `std::string_view` で取得する（未選択時は空を返す）
	std::string_view GetSelectedText() const noexcept;

	/// @brief 現在の文字列を取得する
	std::string_view GetContent() const noexcept { return content; }

	/// @brief 現在カーソルがある1行全体を選択範囲に設定する
	void SelectCurrentLine();

	/// @brief 現在のカーソル行の1つ上の行に改行を挿入し、カーソルを新しい空行へ移動する
	void InsertNewLineAboveCursor();

	/// @brief 選択中なら選択文字列を直後に複製し、未選択なら現在のカーソル行を1行下に複製する
	void DuplicateSelectionOrLine();


private:
	template<typename T>
	struct CallbackEntry
	{
		CallbackId id{};
		T callback{};
	};

	/// @brief 選択操作の起点となる総文字インデックス
	uint32_t selectionAnchor_{ 0 };

	/// @brief 上下移動時に維持したい行内の希望列位置
	uint32_t preferredCount_{ 0 };

	/// @brief 移動時に選択を拡張するかどうか
	bool selectExtend_{ false };

	/// @brief 次に発行するコールバックID
	CallbackId nextCallbackId_{ 1 };

	/// @brief 登録されたテキスト変更コールバック一覧
	std::vector<CallbackEntry<ContentChangedCallback>> onContentChangedCallbacks_{};

	/// @brief 登録されたカーソル変更コールバック一覧
	std::vector<CallbackEntry<CursorChangedCallback>> onCursorChangedCallbacks_{};

	/// @brief 移動前に選択の起点を確定する
	void PrepareSelectionBeforeMove();

	/// @brief 移動後に選択範囲（selectedBegin / selectedCount / isSelect）を更新する
	void UpdateSelectionAfterMove();

	/// @brief content を更新し、キャッシュ再構築とカーソル同期・通知を行う
	void ApplyContentUpdate(const std::string_view _content, const uint32_t _targetCursorIndex, const bool _clearSelection);

	/// @brief 登録された全コールバックへテキスト変更を通知する
	void NotifyContentChanged() const;

	/// @brief 登録された全コールバックへカーソル変更を通知する
	void NotifyCursorChanged() const;

	/// @brief 上下移動時に維持したい行内の希望表示幅（半角=1, 全角/日本語=2）
	uint32_t preferredWidth_{ 0 };

	/// @brief 指定行・指定文字数までの表示幅合計を返す
	uint32_t CalcLineWidthUpTo(const uint32_t _line, const uint32_t _charCount) const;

	/// @brief 指定行で希望表示幅に最も近い文字インデックス（行内）を返す
	uint32_t FindCharCountByDisplayWidth(const uint32_t _line, const uint32_t _targetWidth) const;
};