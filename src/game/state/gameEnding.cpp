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
#include "lcd/book.h"
#include "game/stage/stage.h"
#include "game/spring.h"
#include "render/camera/cameraTransition.h"
#include "render/camera/cameraShot.h"
#include "core/manager.h"
#include "scene/game.h"
#include "scene/ranking.h"
#include "scene/rankingSetting.h"
#include "ui/score.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr int BOOK_REDUCTION_FRAME = 90;				// 本が縮小する合計フレーム
	constexpr int CAMERA_TRANSITION_PLAYER_TO_FIELD = 60;	// プレイヤー -> フィールドカメラへの遷移フレーム
	constexpr int CAMERA_TRANSITION_FIELD_TO_INTRO = 60;	// フィールドカメラ -> イントロ用カメラへの遷移フレーム
	constexpr int BOOK_ALPHA_INCREASE_FRAME = 60;			// 本が不透明になる合計フレーム
	constexpr float BOOK_REDUCTION_PER_FRAME = 1.0f / static_cast<float>(BOOK_REDUCTION_FRAME);					// 1フレームに増加するサイズ割合
	constexpr float BOOK_ALPHA_INCREASE_PER_FRAME = 1.0f / static_cast<float>(BOOK_ALPHA_INCREASE_FRAME);		// 1フレームに増加するα値
	const Vector2 BOOK_SIZE = Vector2(1000.0f, 640.0f);		// 本の縮小前サイズ
}

//==================================================================================
// --- エンディングの開始処理 ---
//==================================================================================
void CGameEnding::OnEnter(CGame *pGame)
{
	CCameraHolder *pHolder = pGame->GetCameraHolder();		// カメラホルダー
	CCamera *pPlayerCam = pHolder->GetCamera(static_cast<int>(CGame::CAMERA::PLAYER));			// プレイヤーカメラ
	CCamera *pFieldCam = pHolder->GetCamera(static_cast<int>(CGame::CAMERA::FIELD));			// フィールドカメラ
	CStage *pStage = GetStage(pGame);			// ステージ

	if (CMealManager *pMealManager = CObject::FindAnyObjectByType<CMealManager>(CMealManager::GetDefaultPriority()))
	{ // 食べ物関連の処理を終了
		pMealManager->Uninit();
	}

	if (pStage)
	{ // ステージをリセット
		pStage->Reset();
	}

	auto vpTrans = CObject::FindObjectsByType<CCameraTransition>(CCameraTransition::GetDefaultPriority());
	for (auto pTrans : vpTrans)
	{ // 現存するカメラ遷移を終了
		pTrans->Uninit();
	}

	auto vpShot = CObject::FindObjectsByType<CCameraShot>(CCameraShot::GetDefaultPriority());
	for (auto pShot : vpShot)
	{ // 現存するカメラ遷移を終了
		pShot->Uninit();
	}

	// カメラをフィールドカメラに遷移
	CCameraTransition::Create(pHolder, pPlayerCam, pFieldCam, CAMERA_TRANSITION_PLAYER_TO_FIELD);

	// 本を検索
	m_pBook = CBook::Find();

	if (CScore *pScore = CScore::Find())
	{ // 送信するスコアを控える (スコア表示は沈みきると破棄されるため、ここで取得)
		m_nScore = pScore->GetTotalScore();
	}
}

//==================================================================================
// --- エンディングの更新処理 ---
//==================================================================================
void CGameEnding::OnUpdate(CGame *pGame)
{
	CCameraHolder *pHolder = pGame->GetCameraHolder();		// カメラホルダー
	CCamera *pFocus = pHolder->GetFocus();					// フォーカス中のカメラ
	CCamera *pPlayerCam = pHolder->GetCamera(static_cast<int>(CGame::CAMERA::PLAYER));			// プレイヤーカメラ
	CCamera *pFieldCam = pHolder->GetCamera(static_cast<int>(CGame::CAMERA::FIELD));			// フィールドカメラ
	CCamera *pIntroduceCam = pHolder->GetCamera(static_cast<int>(CGame::CAMERA::INTRODUCE));	// イントロ用カメラ
	CPlayer *pPlayer = GetPlayer(pGame);		// プレイヤー
	CStage *pStage = GetStage(pGame);			// ステージ
	std::span<CSpring*> vpSpring = GetSprings(pGame);		// バネ配列

	// ステージの動きを止める
	if (pStage) pStage->SetInvalidFrame(1);

	if (m_pBook != nullptr)
	{ // null参照防止
		if (m_nCounterAlphaFrame < BOOK_ALPHA_INCREASE_FRAME)
		{ // 本のα値を増加させる
			m_pBook->SetAlpha((BOOK_ALPHA_INCREASE_PER_FRAME * m_nCounterAlphaFrame));
			m_nCounterAlphaFrame++;

			// プレイヤーの動きを止める
			if (pPlayer) pPlayer->Freeze(1);
		}
		else if (pPlayer != nullptr && pPlayer->IsDespawn() == false)
		{ // プレイヤーが未だデスポーンしていなければ、デスポーンさせる
			pPlayer->Despawn();
			for (CSpring *pSpring : vpSpring)
			{ // バネがまだ無効な場合、有効にする
				if (pSpring != nullptr) pSpring->Despawn();
			}
		}
		else if (m_bWasBookClosed == false && pPlayer == nullptr)
		{ // 不透明になってプレイヤーも消えたなら、本を閉じる
			m_pBook->Close();
			m_bWasBookClosed = true;
		}
		else if(m_pBook->GetState() == CBook::STATE::STAY && m_bWasBookClosed == true)
		{ // アニメーションが終わったら、本を縮小させ見えなくしつつ、カメラも移動させる
			Vector2 size;
			const float fTime = BOOK_REDUCTION_PER_FRAME * (m_nCounterReductionFrame + 1);
			m_pBook->SetSize(*D3DXVec2Lerp(&size,
				&BOOK_SIZE,
				&VECTOR2_NULL,
				fTime));

			if (m_nCounterReductionFrame == 0)
			{ // 縮小開始フレームなら、カメラを移動
				CCameraTransition::Create(pHolder, pFieldCam, pIntroduceCam, CAMERA_TRANSITION_FIELD_TO_INTRO);
			}

			// 縮小し終わったら、ゲームを終了する
			m_nCounterReductionFrame++;
			if (m_nCounterReductionFrame > BOOK_REDUCTION_FRAME)
			{ // ステートを終了
				auto pSetting = std::make_unique<CRankingSetting>();		// ランキングの設定
				pSetting->m_nScore = m_nScore;		// 控えておいたスコアを渡す

				// モードをランキングに遷移
				CManager::GetInstance()->SetMode(CScene::MODE::RANKING, std::move(pSetting));
			}
		}
	}
}

//==================================================================================
// --- エンディングの終了処理 ---
//==================================================================================
void CGameEnding::OnExit(CGame *pGame)
{
}
