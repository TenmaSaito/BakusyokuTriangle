//==================================================================================
//
// スクリプトブロック処理インターフェースのヘッダファイル [scriptBlockHandler.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _SCRIPTBLOCKHANDLER_H_		// インクルードガード
#define _SCRIPTBLOCKHANDLER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include <string_view>

//**********************************************************************************
// *** スクリプトブロック処理インターフェース ***
//**********************************************************************************
class IScriptBlockHandler
{
public:
	virtual ~IScriptBlockHandler() = default;

	virtual bool IsBegin(std::string_view cleanLine) const = 0;		// ブロックの開始キーワードか(完全一致で判定する)
	virtual bool IsEnd(std::string_view cleanLine) const = 0;		// ブロックの終了キーワードか(完全一致で判定する)

	virtual void OnBegin(void) = 0;								// ブロック開始時の処理(前のブロックで読んだ値をリセット)
	virtual void ReadLine(std::string_view cleanLine) = 0;		// ブロック内の1行を読み込み
	virtual void OnEnd(void) = 0;								// ブロック終了時の処理(読み込んだ値で生成)

protected:
	IScriptBlockHandler() = default;

	// インターフェース経由のコピーによるスライシング防止
	IScriptBlockHandler(const IScriptBlockHandler&) = delete;
	IScriptBlockHandler &operator=(const IScriptBlockHandler&) = delete;
};
#endif
