//==================================================================================
// 
// ゲームのチュートリアルステートのソースファイル [gameTutorial.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/state/gameTutorial.h"
#include "game/state/gameInGame.h"
#include "game/stage/stage.h"
#include "game/item/mealManager.h"
#include "game/player/player.h"
#include "lcd/cursor.h"
#include "lcd/dashedLine.h"
#include "object/2d/object2DLcd.h"
#include "object/3d/stagePolygon3DByLcd.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "input/inputSystem.h"
#include "input/inputKeyboard.h"
#include "input/joypad.h"
#include "render/texture.h"
#include "render/camera/cameraTransition.h"
#include "render/camera/cameraShot.h"
#include "scene/game.h"
#include "sound/sound.h"
#include "util/util.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	const Vector3 INFO_POSITON = SCREEN_MIDDLE;				// チュートリアルポリゴンの位置
	const Vector2 INFO_SIZE = Vector2(300.0f, 150.0f);		// チュートリアルポリゴンのサイズ
	constexpr float INFO_HEIGHT = 60.0f;					// チュートリアルポリゴンの高さ
	const Vector3 INFO_ROTATE = Vector3(-0.6f, 0.0f, 0.0f);	// チュートリアルポリゴンの角度
	constexpr int PHASE_MOVE_FRAME = 120;		// チュートリアルが進む傾ける長さ
	constexpr int PHASE_ITEM_CHANGE_NUM = 4;	// チュートリアルが進むアイテムタイプの変わった回数
	constexpr int PHASE_CLEAR_FRAME = 120;		// チュートリアルクリア演出の長さ
	constexpr std::string_view INFO_TEXTURE[static_cast<int>(CGameTutorial::PHASE::MAX)] =		// 各チュートリアルのテクスチャパス
	{
		"data/TEXTURE/tablet/tutorial/phase_move.png",
		"data/TEXTURE/tablet/tutorial/phase_item.png",
		"data/TEXTURE/tablet/tutorial/phase_next.png",
	};
	constexpr std::string_view SUCCESS_TEXTURE = "data/TEXTURE/tablet/tutorial/phase_success.png";		// チュートリアルクリア時テクスチャパス
	constexpr int CAMERA_TRANSITION_PLAYER_TO_FIELD = 60;		// プレイヤー -> フィールドカメラへの遷移フレーム
}

//==================================================================================
// --- 開始処理 ---
//==================================================================================
void CGameTutorial::OnEnter(CGame *pGame)
{ // ステージを探す
	m_pStage = CStage::Find();
	if (m_pStage == nullptr)
	{ // ステージの取得に失敗したなら、その後の処理をスキップ
		return;
	}

	// チュートリアルのフェーズをリセット
	m_phase = PHASE::MOVE;

	CStagePolygon3DByLcd::LCD lcd = {};		// LCD情報
	lcd.pos = INFO_POSITON;
	lcd.size = INFO_SIZE;
	lcd.lcdSize = SCREEN_SIZE;

	// チュートリアルポリゴンを生成
	m_pInfoShadow = CObject2DLcd::Create(INFO_POSITON, INFO_SIZE);
	if (m_pInfoShadow != nullptr)
	{ // テクスチャと色を設定
		m_pInfoShadow->BindTexture(CServiceLocator::GetTexture()->Register(INFO_TEXTURE[static_cast<int>(m_phase)]));
		m_pInfoShadow->SetColor(Color(0.0f, 0.0f, 0.0f, 1.0f));
	}

	m_pTutorialInfo = CStagePolygon3DByLcd::Create(lcd, INFO_HEIGHT, INFO_ROTATE, m_pStage);
	if (m_pTutorialInfo != nullptr)
	{ // テクスチャと色と影を設定
		m_pTutorialInfo->BindTexture(CServiceLocator::GetTexture()->Register(INFO_TEXTURE[static_cast<int>(m_phase)]));
		m_pTutorialInfo->SetShadow(m_pInfoShadow);
		m_pTutorialInfo->SetColor(Color(1.0f, 1.0f, 1.0f, 0.9f));
	}
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CGameTutorial::OnUpdate(CGame *pGame)
{ // null参照防止
	if (Util::IsAnyNullptr(m_pStage, m_pInfoShadow, m_pTutorialInfo)) return;

	switch (m_phase)
	{
	case PHASE::MOVE:		// 動かし方のチュートリアル
		OnMove(pGame);
		break;

	case PHASE::ITEM:		// アイテム取得のチュートリアル
		OnItem(pGame);
		break;

	case PHASE::NEXT:		// ゲーム開始待機
		OnNext(pGame);
		break;
	}

	CInputSystem *pInputSystem = CInputSystem::GetInstance();		// インプットシステム
	CInputKeyboard *pKeyboard = pInputSystem->GetKeyboard();	// キーボード
	CJoypad *pJoypad = pInputSystem->GetJoypad();		// ジョイパッド

	if ((pKeyboard->GetTrigger(DIK_RETURN)
		|| pJoypad->GetTrigger(CJoypad::KEY::A)
		|| pJoypad->GetTrigger(CJoypad::KEY::BACK))
		&& m_phase != PHASE::NEXT
		&& CManager::GetInstance()->GetEnablePause() == false)
	{
		CCameraHolder *pHolder = pGame->GetCameraHolder();		// カメラホルダー
		CCamera *pFocus = pHolder->GetFocus();					// フォーカス中のカメラ
		CCamera *pFieldCam = pHolder->GetCamera(static_cast<int>(CGame::CAMERA::FIELD));		// フィールドカメラ
		CCamera *pPlayerCam = pHolder->GetCamera(static_cast<int>(CGame::CAMERA::PLAYER));		// プレイヤーカメラ

		// ゲーム開始フラグを立てて、カメラをフィールドカメラに遷移させる
		CCameraTransition::Create(pHolder, pPlayerCam, pFieldCam, CAMERA_TRANSITION_PLAYER_TO_FIELD);
		m_bGameStart = true;

		m_phase = PHASE::NEXT;

		// ゲーム開始待機のテクスチャに変更
		m_pInfoShadow->BindTexture(CServiceLocator::GetTexture()->Register(INFO_TEXTURE[static_cast<int>(m_phase)]));
		m_pTutorialInfo->BindTexture(CServiceLocator::GetTexture()->Register(INFO_TEXTURE[static_cast<int>(m_phase)]));
	}

	m_nCounterFrame++;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CGameTutorial::OnExit(CGame *pGame)
{ // 各チュートリアルポリゴンを終了
	CObject::SafeUninit(m_pInfoShadow);
	CObject::SafeUninit(m_pTutorialInfo);
	CObject::SafeUninit(m_pCursor);

	// チュートリアル用の食べ物管理を終了 (インゲームで生成する分と重複しないように)
	CObject::SafeUninit(m_pMealManager);

	// BGM停止 (インゲームのBGMと重ならないように)
	CServiceLocator::GetSound()->Stop(CSound::LABEL::BGM_TUTORIAL);
}

//==================================================================================
// --- 傾けチュートリアル処理 ---
//==================================================================================
void CGameTutorial::OnMove(CGame *pGame)
{
	// 傾けていたら、傾けフレーム数を増加
	if (m_pStage->IsLeanInput()) m_nFrameLean++;
	if (m_nFrameLean >= PHASE_MOVE_FRAME)
	{ // チュートリアルクリア演出を呼ぶ
		OnClear(pGame);
	}

	if (m_nFrameSuccess > PHASE_CLEAR_FRAME)
	{ // アイテム取得のフェーズに映る
		m_phase = PHASE::ITEM;

		// アイテム取得のテクスチャに変更
		m_pInfoShadow->BindTexture(CServiceLocator::GetTexture()->Register(INFO_TEXTURE[static_cast<int>(m_phase)]));
		m_pTutorialInfo->BindTexture(CServiceLocator::GetTexture()->Register(INFO_TEXTURE[static_cast<int>(m_phase)]));
	
		// チュートリアル用のMealManager生成
		CCameraHolder *pCameraHolder = pGame->GetCameraHolder();		// ゲームシーンが所有するカメラ
		m_pMealManager = CMealManager::Create("data/SCRIPT/itemSetting.txt",
			GetPlayer(pGame),
			m_pStage,
			CGameRule::RULE::TUTORIAL,
			pCameraHolder,
			pCameraHolder->GetCamera(static_cast<int>(CGame::CAMERA::PLAYER)),
			pCameraHolder->GetCamera(static_cast<int>(CGame::CAMERA::FIELD)));
		if (m_pMealManager != nullptr)
		{ // 次に取得するべきアイテムの種類を取得
			m_nItemType = m_pMealManager->GetNextType();
		}

		// カーソル生成 (ルールが生成したCMealManagerを参照する)
		m_pCursor = CCursor::Create(CObject::FindAnyObjectByType<CPlayer>(),
			CObject::FindAnyObjectByType<CMealManager>(),
			*CObject::FindAnyObjectByType<CStage>()->GetSize());

		m_nFrameSuccess = 0;		// クリア演出フレーム数リセット
	}
}

//==================================================================================
// --- アイテム取得チュートリアル処理 ---
//==================================================================================
void CGameTutorial::OnItem(CGame *pGame)
{ // null参照防止
	if (m_pMealManager == nullptr) return;

	if (m_nItemType != m_pMealManager->GetNextType())
	{ // もし以前と違う種類になっていれば、変わった回数を増やし今の種類を保存
		m_nItemType = m_pMealManager->GetNextType();
		m_nCntChangeItemType++;
	}

	// 一定回数アイテムの種類が変わったら
	if (m_nCntChangeItemType >= PHASE_ITEM_CHANGE_NUM)
	{ // チュートリアルクリア演出を呼ぶ
		OnClear(pGame);
	}

	if (m_nFrameSuccess > PHASE_CLEAR_FRAME)
	{ // ゲーム開始待機のフェーズに映る
		m_phase = PHASE::NEXT;

		// ゲーム開始待機のテクスチャに変更
		m_pInfoShadow->BindTexture(CServiceLocator::GetTexture()->Register(INFO_TEXTURE[static_cast<int>(m_phase)]));
		m_pTutorialInfo->BindTexture(CServiceLocator::GetTexture()->Register(INFO_TEXTURE[static_cast<int>(m_phase)]));
	
		m_nFrameSuccess = 0;		// クリア演出フレーム数リセット
	}
}

//==================================================================================
// --- ゲーム開始待機処理 ---
//==================================================================================
void CGameTutorial::OnNext(CGame *pGame)
{
	CInputSystem *pInputSystem = CInputSystem::GetInstance();		// インプットシステム
	CInputKeyboard *pKeyboard = pInputSystem->GetKeyboard();	// キーボード
	CJoypad *pJoypad = pInputSystem->GetJoypad();		// ジョイパッド
	CCameraHolder *pHolder = pGame->GetCameraHolder();		// カメラホルダー
	CCamera *pFocus = pHolder->GetFocus();					// フォーカス中のカメラ
	CCamera *pFieldCam = pHolder->GetCamera(static_cast<int>(CGame::CAMERA::FIELD));		// フィールドカメラ
	CCamera *pPlayerCam = pHolder->GetCamera(static_cast<int>(CGame::CAMERA::PLAYER));		// プレイヤーカメラ

	if ((pKeyboard->GetTrigger(DIK_RETURN)
		|| pJoypad->GetTrigger(CJoypad::KEY::A)
		|| pJoypad->GetTrigger(CJoypad::KEY::BACK))
		&& m_bGameStart == false
		&& CManager::GetInstance()->GetEnablePause() == false)
	{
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

		// ゲーム開始フラグを立てて、カメラをフィールドカメラに遷移させる
		CCameraTransition::Create(pHolder, pPlayerCam, pFieldCam, CAMERA_TRANSITION_PLAYER_TO_FIELD);
		m_bGameStart = true;
	}

	if (m_bGameStart == true 
		&& pFocus == pFieldCam)
	{ // ゲーム開始フラグが立っていて、カメラが遷移し終わったら
		m_pMachine->ChangeState(std::make_unique<CGameInGame>());
	}
}

//==================================================================================
// --- クリア演出処理 ---
//==================================================================================
void CGameTutorial::OnClear(CGame *pGame)
{
	if (m_nFrameSuccess == 0)
	{ // 正解音を再生
		CServiceLocator::GetSound()->Play(CSound::LABEL::SE_SUCCESS);

		// チュートリアルクリア演出のテクスチャに変更
		m_pInfoShadow->BindTexture(CServiceLocator::GetTexture()->Register(SUCCESS_TEXTURE));
		m_pTutorialInfo->BindTexture(CServiceLocator::GetTexture()->Register(SUCCESS_TEXTURE));
	}
	m_nFrameSuccess++;
}