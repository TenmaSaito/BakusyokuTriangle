//==================================================================================
// 
// シーンクラスのソースファイル [scene.cpp]
// Author : TENMA SAITO
// Date   : 2026/6/24
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "scene/scene.h"
#include "scene/title.h"
#include "scene/game.h"
#include "scene/ranking.h"
#include "scene/result.h"
#include "core/manager.h"

//==================================================================================
// --- モードの設定処理 (pOutに代入後初期化) ---
//==================================================================================
CScene *CScene::Create(const ManagerContext::SceneContext &sceneContext,
	const MODE mode, 
	std::unique_ptr<CScene> &rpOut)
{
	CScene *pScene = nullptr;		// 生成したシーン

	// モード別にインスタンス生成
	switch (mode)
	{
	case MODE::TITLE:	// タイトルシーンを生成
		pScene = new CTitle;
		break;

	case MODE::GAME:		// ゲームシーンを生成
		pScene = new CGame;
		break;

	case MODE::RANKING:	// ランキングシーンを生成
		pScene = new CRanking;
		break;

	case MODE::RESULT:	// リザルトシーンを生成
		pScene = new CResult;
		break;
	}

	// ポインタ設定
	rpOut.reset(pScene);

	if (pScene != nullptr)
	{ // 生成成功時、シーンの初期化
		pScene->Init(sceneContext);
	}

	return pScene;
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CScene::CScene(const MODE mode)
{ // メンバ変数のクリア
	m_mode = mode;
	m_pCameraHolder = std::make_unique<CCameraHolder>();
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CScene::~CScene()
{
}