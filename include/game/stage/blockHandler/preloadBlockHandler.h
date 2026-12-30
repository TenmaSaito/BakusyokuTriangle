//==================================================================================
//
// リソース事前読み込みブロック処理クラスのヘッダーファイル [preloadBlockHandler.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _PRELOAD_BLOCK_HANDLER_H_		// インクルードガード
#define _PRELOAD_BLOCK_HANDLER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "core/scriptBlockHandler.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CTexture;

//**********************************************************************************
// *** リソース事前読み込みブロック処理クラス (PRELOAD ～ END_PRELOAD) ***
//**********************************************************************************
class CPreloadBlockHandler : public IScriptBlockHandler
{
public:
	CPreloadBlockHandler(CTexture *pTexture);
	~CPreloadBlockHandler() override;

	bool IsBegin(std::string_view cleanLine) const override;
	bool IsEnd(std::string_view cleanLine) const override;

	void OnBegin(void) override;
	void ReadLine(std::string_view cleanLine) override;
	void OnEnd(void) override;

private:
	CTexture *m_pTexture = nullptr;		// テクスチャ管理クラス
};
#endif
