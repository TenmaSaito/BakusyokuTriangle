//==================================================================================
// 
// マップスクリプト読み込みクラスのソースファイル [mapLoader.cpp]
// Author : TENMA SAITO
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/stage/mapLoader.h"
#include "game/stage/stage.h"
#include "object/base/parentable.h"
#include "game/stage/blockHandler/preloadBlockHandler.h"
#include "game/stage/blockHandler/timerBlockHandler.h"
#include "game/stage/blockHandler/scoreBlockHandler.h"
#include "game/stage/blockHandler/playerBlockHandler.h"
#include "game/stage/blockHandler/fieldBlockHandler.h"
#include "game/stage/blockHandler/wallBlockHandler.h"
#include "game/stage/blockHandler/springBlockHandler.h"

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CMapLoader::CMapLoader(CTexture *pTexture)
{ // 各ブロックのハンドラーを登録
	AddHandler(std::make_unique<CPreloadBlockHandler>(pTexture));
	AddHandler(std::make_unique<CTimerBlockHandler>(pTexture));
	AddHandler(std::make_unique<CScoreBlockHandler>(pTexture));
	AddHandler(std::make_unique<CPlayerBlockHandler>(m_vpParentable));
	AddHandler(std::make_unique<CFieldBlockHandler>(m_pStage));
	AddHandler(std::make_unique<CWallBlockHandler>(pTexture, m_vpParentable));
	AddHandler(std::make_unique<CSpringBlockHandler>(m_vpParentable));
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CMapLoader::~CMapLoader()
{
}

//==================================================================================
// --- スクリプト読み込み処理 ---
//==================================================================================
HRESULT CMapLoader::Load(std::string_view path)
{
	// 前回の読み込み結果をリセット
	m_vpParentable.clear();
	m_pStage = nullptr;

	// スクリプトを読み込み、各オブジェクトを配置
	HRESULT hr = CDefaultScriptLoader::Load(path);		// 読み込み結果

	if (m_pStage != nullptr)
	{ // ステージがnullでなければ、各オブジェクトの親に設定
		for (auto &pParentable : m_vpParentable)
		{
			pParentable->SetParent(m_pStage->GetMatrix());
		}
	}

	return hr;
}
