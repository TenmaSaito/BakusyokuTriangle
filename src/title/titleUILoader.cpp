//==================================================================================
//
// タイトルUIスクリプト読み込みクラスのソースファイル [titleUILoader.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "title/titleUILoader.h"
#include "game/stage/blockHandler/preloadBlockHandler.h"
#include "game/stage/blockHandler/lcdBackgroundBlockHandler.h"
#include "game/stage/blockHandler/lcdObjectBlockHandler.h"
#include "game/stage/blockHandler/statusBarBlockHandler.h"

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CTitleUILoader::CTitleUILoader(CTexture *pTexture)
{ // UIの各ブロックのハンドラーを登録
	AddHandler(std::make_unique<CPreloadBlockHandler>(pTexture));
	AddHandler(std::make_unique<CLcdBackgroundBlockHandler>());
	AddHandler(std::make_unique<CLcdObjectBlockHandler>(pTexture));
	AddHandler(std::make_unique<CStatusBarBlockHandler>(pTexture));
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CTitleUILoader::~CTitleUILoader()
{
}
