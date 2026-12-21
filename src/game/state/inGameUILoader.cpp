//==================================================================================
//
// インゲームUIスクリプト読み込みクラスのソースファイル [inGameUILoader.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/state/inGameUILoader.h"
#include "game/stage/blockHandler/preloadBlockHandler.h"
#include "game/stage/blockHandler/timerBlockHandler.h"
#include "game/stage/blockHandler/scoreBlockHandler.h"

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CInGameUILoader::CInGameUILoader(CTexture *pTexture)
{ // UIの各ブロックのハンドラーを登録
	AddHandler(std::make_unique<CPreloadBlockHandler>(pTexture));
	AddHandler(std::make_unique<CTimerBlockHandler>(pTexture));
	AddHandler(std::make_unique<CScoreBlockHandler>(pTexture));
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CInGameUILoader::~CInGameUILoader()
{
}
