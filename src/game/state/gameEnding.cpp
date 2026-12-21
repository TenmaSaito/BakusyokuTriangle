//==================================================================================
// 
// ゲームのエンディングステートのソースファイル [gameEnding.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/15
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/state/gameEnding.h"
#include "game/item/mealManager.h"
#include "game/player/player.h"
#include "game/lcd/book.h"
#include "game/stage/stage.h"
#include "render/camera/cameraTransition.h"
#include "scene/game.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr int CAMERA_TRANSITION_PLAYER_TO_FIELD = 60;	// プレイヤー -> フィールドカメラへの遷移フレーム
	constexpr int BOOK_ALPHA_INCREASE_FRAME = 60;			// 本が不透明になる合計フレーム
	constexpr float BOOK_ALPHA_INCREASE_PER_FRAME = 1.0f / static_cast<float>(BOOK_ALPHA_INCREASE_FRAME);		// 1フレームに増加するα値
}

//==================================================================================
// --- エンディングの開始処理 ---
//==================================================================================
void CGameEnding::OnEnter(CGame *pGame)
{
	CCameraHolder *pHolder = pGame->GetCameraHolder();		// カメラホルダー
	CCamera *pFocus = pHolder->GetFocus();					// フォーカス中のカメラ
	CCamera *pPlayerCam = pHolder->GetCamera(static_cast<int>(CGame::CAMERA::PLAYER));			// プレイヤーカメラ
	CCamera *pFieldCam = pHolder->GetCamera(static_cast<int>(CGame::CAMERA::FIELD));			// フィールドカメラ

	if (CMealManager *pMealManager = CObject::FindAnyObjectByType<CMealManager>(CMealManager::GetDefaultPriority()))
	{ // 食べ物関連の処理を終了
		pMealManager->Uninit();
	}

	// カメラをフィールドカメラに遷移
	CCameraTransition::Create(pHolder, pPlayerCam, pFieldCam, CAMERA_TRANSITION_PLAYER_TO_FIELD);

	// 本を検索
	m_pBook = CBook::Find();
}

//==================================================================================
// --- エンディングの更新処理 ---
//==================================================================================
void CGameEnding::OnUpdate(CGame *pGame)
{
	CPlayer *pPlayer = GetPlayer(pGame);		// プレイヤー
	CStage *pStage = GetStage(pGame);			// ステージ

	// プレイヤーとステージの動きを止める
	if (pPlayer) pPlayer->Freeze(1);
	if (pStage) pStage->SetInvalidFrame(1);

	if (m_pBook != nullptr && m_nCounterAlphaFrame < BOOK_ALPHA_INCREASE_FRAME)
	{ // 本のα値を増加させる
		m_pBook->SetAlpha((BOOK_ALPHA_INCREASE_PER_FRAME * m_nCounterAlphaFrame));
		m_nCounterAlphaFrame++;
	}
	else if (pPlayer != nullptr && pPlayer->IsDespawn() == false)
	{ // プレイヤーが未だデスポーンしていなければ、デスポーンさせる
		pPlayer->Despawn();
	}
	else if(m_pBook->GetState() == CBook::STATE::STAY)
	{ // 不透明になった為、本を閉じる
		m_pBook->Close();
	}
}

//==================================================================================
// --- エンディングの終了処理 ---
//==================================================================================
void CGameEnding::OnExit(CGame *pGame)
{
}
