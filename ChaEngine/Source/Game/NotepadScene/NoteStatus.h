#pragma once
#include <cstdint>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>
#include <Game/Game.h>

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

	bool isSelect{ false };  ///< 選択範囲が存在するか（selectedCount > 0）
};

struct NoteStatus : ObjectBase<NoteStatusData>
{
	/// @brief 次のカーソル移動時に選択を拡張するか（Shift 押下状態など）を設定する
	/// @param _extend 拡張するなら true
	void SetSelectExtend(const bool _extend);

	/// @brief 現在の選択範囲を解除する
	void ClearSelection();

	/// @brief ノートの内容を設定し、行・文字キャッシュを更新する
	/// @param _content ノートの内容
	void SetContent(const std::string_view _content);

	/// @brief カーソルを1文字上へ移動する
	void MoveUp();

	/// @brief カーソルを1文字下へ移動する
	void MoveDown();

	/// @brief カーソルを1文字左へ移動する
	void MoveLeft();

	/// @brief カーソルを1文字右へ移動する
	void MoveRight();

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

private:
	/// @brief 選択操作の起点となる総文字インデックス
	uint32_t selectionAnchor_{ 0 };

	/// @brief 上下移動時に維持したい行内の希望列位置
	uint32_t preferredCount_{ 0 };

	/// @brief 移動時に選択を拡張するかどうか
	bool selectExtend_{ false };

	/// @brief 移動前に選択の起点を確定する
	void PrepareSelectionBeforeMove();

	/// @brief 移動後に選択範囲（selectedBegin / selectedCount / isSelect）を更新する
	void UpdateSelectionAfterMove();
};