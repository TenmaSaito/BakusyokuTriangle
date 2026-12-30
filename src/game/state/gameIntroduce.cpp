//==================================================================================
// 
// ゲームのイントロステートのソースファイル [gameIntroduce.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/15
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/state/gameIntroduce.h"
#include "game/state/gameTutorial.h"
#include "render/camera/cameraTransition.h"
#include "game/state/gameIntroduceCamera.h"
#include "game/player/player.h"
#include "game/stage/stage.h"
#include "game/spring.h"
#include "lcd/book.h"
#include "scene/game.h"
#include "core/serviceLocator.h"
#include "sound/sound.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr int BOOK_SCALING_FRAME = 90;			// 本が拡大する合計フレーム
	constexpr int BOOK_STAY_DECREASE_FRAME = 120;	// 本の状態遷移の待機フレーム
	constexpr int BOOK_ALPHA_DECREASE_FRAME = 60;	// 本が透明になる合計フレーム
	constexpr float BOOK_SCALING_PER_FRAME = 1.0f / static_cast<float>(BOOK_SCALING_FRAME);		// 1フレームに増加するサイズ割合
	constexpr float BOOK_ALPHA_DECREASE_PER_FRAME = 1.0f / static_cast<float>(BOOK_ALPHA_DECREASE_FRAME);		// 1フレームに減少するα値
	constexpr int INTRODUCE_FRAME = 60 * 10;		// イントロの時間
	constexpr int CAMERA_TRANSITION_INTRO_TO_FIELD = 60;		// イントロ用 -> フィールドカメラへの遷移フレーム
	constexpr int CAMERA_TRANSITION_FIELD_TO_PLAYER = 60;		// フィールド -> プレイヤーカメラへの遷移フレーム
	constexpr int CAMERA_TRANSITION_FRAME = 75;		// カメラの遷移時間
	const Vector3 BOOK_SPAWN_POS = SCREEN_MIDDLE;	// 本の出現位置
	const Vector2 BOOK_SIZE = Vector2(1000.0f, 640.0f);		// 本の拡大後サイズ
}

//==================================================================================
// --- 開始処理 ---
//==================================================================================
void CGameIntroduce::OnEnter(CGame *pGame)
{ // イントロ用カメラを取得し、フォーカスに指定
	CCameraHolder *pHolder = pGame->GetCameraHolder();		// カメラホルダー
	CCamera *pCamera = pHolder->GetCamera(static_cast<int>(CGame::CAMERA::INTRODUCE));
	pHolder->SetFocus(pCamera);

	// 本を作成
	m_pBook = CBook::Create(BOOK_SPAWN_POS, VECTOR2_NULL);

	// BGM再生 (チュートリアルの終了時に停止する)
	CServiceLocator::GetSound()->Play(CSound::LABEL::BGM_TUTORIAL);
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CGameIntroduce::OnUpdate(CGame *pGame)
{
	CCameraHolder *pHolder = pGame->GetCameraHolder();		// カメラホルダー
	CCamera *pFocus = pHolder->GetFocus();					// フォーカス中のカメラ
	CCamera *pPlayerCam = pHolder->GetCamera(static_cast<int>(CGame::CAMERA::PLAYER));			// プレイヤーカメラ
	CCamera *pFieldCam = pHolder->GetCamera(static_cast<int>(CGame::CAMERA::FIELD));			// フィールドカメラ
	CCamera *pIntroduceCam = pHolder->GetCamera(static_cast<int>(CGame::CAMERA::INTRODUCE));	// イントロ用カメラ
	CPlayer *pPlayer = GetPlayer(pGame);					// プレイヤー
	std::span<CSpring*> vpSpring = GetSprings(pGame);		// バネ配列

	if (m_nCounterFrame < BOOK_SCALING_FRAME)
	{ // 本のサイズを徐々に拡大させる
		Vector2 size;
		const float fTime = BOOK_SCALING_PER_FRAME * (m_nCounterFrame + 1);
		m_pBook->SetSize(*D3DXVec2Lerp(&size, 
			&VECTOR2_NULL,
			&BOOK_SIZE, 
			fTime));
		if (fTime >= 1.0f)
		{ // サイズの拡大終了後、本を開く
			m_pBook->Open();
		}
	}
	else if (m_pBook->GetState() == CBook::STATE::STAY)
	{
		if (m_bWasTransitionToField == false)
		{ // カメラのフォーカス先がイントロ用カメラだったら
			// フィールドカメラの遷移を開始
			CCameraTransition::Create(pHolder, pIntroduceCam, pFieldCam, CAMERA_TRANSITION_INTRO_TO_FIELD);
			m_bWasTransitionToField = true;
		}
		else if (pPlayer->IsEnable() == false)
		{ // プレイヤーがまだ無効だったら、有効にする
			pPlayer->SetEnable(true);
			for (CSpring *pSpring : vpSpring)
			{ // バネがまだ無効な場合、有効にする
				if (pSpring != nullptr) pSpring->SetEnable(true);
			}
		}
		else if (m_nCounterAlphaFrame <= BOOK_ALPHA_DECREASE_FRAME 
			&& pFocus == pHolder->GetCamera(static_cast<int>(CGame::CAMERA::FIELD)))
		{ // 本のα値を徐々に減らす
			m_pBook->SetAlpha(1.0f - (BOOK_ALPHA_DECREASE_PER_FRAME * m_nCounterAlphaFrame));
			m_nCounterAlphaFrame++;
		}
		else if (m_nCounterAlphaFrame > BOOK_ALPHA_DECREASE_FRAME
			&& m_bWasTransitionToPlayer == false)
		{ // プレイヤーカメラへ遷移
			CCameraTransition::Create(pHolder, pFieldCam, pPlayerCam, CAMERA_TRANSITION_FIELD_TO_PLAYER);
			m_bWasTransitionToPlayer = true;
		}
	}

	if (pFocus == pPlayerCam)
	{ // プレイヤーカメラに遷移し終わったら、インゲームに移行
		m_pMachine->ChangeState(std::make_unique<CGameTutorial>());
	}
	else if (CStage *pStage = GetStage(pGame))
	{ // 遷移が終わっていないなら、ステージの傾き入力を無効にする
		pStage->SetInvalidFrame(1);
	}

	m_nCounterFrame++;		// フレームカウント増加
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CGameIntroduce::OnExit(CGame *pGame)
{ 
}
