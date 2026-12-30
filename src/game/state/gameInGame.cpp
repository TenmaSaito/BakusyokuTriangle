//==================================================================================
// 
// ゲームのインゲームステートのソースファイル [gameInGame.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/15
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/state/gameInGame.h"
#include "ui/score.h"
#include "ui/scoreFloat.h"
#include "ui/timerFloat.h"
#include "scene/gameSetting.h"
#include "game/stage/stage.h"
#include "lcd/cursor.h"
#include "game/item/mealManager.h"
#include "game/player/player.h"
#include "game/state/gameEnding.h"
#include "effect/screenEffect.h"
#include "core/serviceLocator.h"
#include "core/serviceLocator.h"
#include "sound/sound.h"
#include "scene/game.h"
#include "render/texture.h"
#include "render/camera/cameraTransition.h"
#include "render/camera/cameraShot.h"
#include "ui/timer.h"
#include "game/state/inGameUILoader.h"
#include "lcd/cursor.h"
#include "lcd/dashedLine.h"
#include "object/2d/object2DLcd.h"
#include "object/3d/stagePolygon3DByLcd.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view SERVER_IPADDRESS = "127.0.0.1";		// ランキングサーバーのIPアドレス
	constexpr u_short SERVER_PORT = 22333;							// ランキングサーバーのポート番号
	const Color DAMAGE_FLASH_COLOR = Color(1.0f, 0.0f, 0.0f, 0.0f);	// スクリーンエフェクトの色
	constexpr float DAMAGE_FLASH_FRAME = 60.0f;		// スクリーンエフェクトの時間 (フレーム)
	const Vector3 FIELD_CAMERA_POS = Vector3(0.0f, 1500.0f, -400.0f);	// フィールドカメラの視点
	constexpr std::string_view UI_SCRIPT_PATH = "data/SCRIPT/inGameUIInLCD.ini";	// インゲームUIの配置ファイルのパス
	constexpr std::string_view KCAL_TEXTURE = "data/TEXTURE/tablet/kcal.png";		// kcalのテクスチャ
	const Vector3 KCAL_POS = Vector3(1113.0f, 91.5f, 0.0f);		// kcalのLCD上の位置 (中心)
	const Vector2 KCAL_SIZE = Vector2(90.0f, 49.5f);			// kcalのLCD上のサイズ
	const Vector3 KCAL_ROT = Vector3(-0.6f, 0.0f, 0.0f);		// 浮かせたkcalの角度 (プレイヤーカメラの正面を向く)
	constexpr float KCAL_HEIGHT = 40.0f;			// kcalを浮かせる高さ
	constexpr float KCAL_SHADOW_ALPHA = 0.3f;		// kcalの影のα値
	constexpr int CAMERA_TRANSITION_FOCUS_TO_PLAYER = 120;		// フォーカス -> プレイヤーカメラへの遷移フレーム
}

//==================================================================================
// --- インゲームの開始処理 ---
//==================================================================================
void CGameInGame::OnEnter(CGame *pGame)
{ 
	// スクリーンエフェクト生成
	CScreenEffect::Create(DAMAGE_FLASH_COLOR, DAMAGE_FLASH_FRAME);

	// インゲームのUIを生成 (ゲームルールがスコアを参照するため、ルールより先に行う)
	auto pUILoader = std::make_unique<CInGameUILoader>(CServiceLocator::GetTexture());		// インゲームUI読み込みインスタンス
	pUILoader->Load(UI_SCRIPT_PATH);
	m_pTimer = CTimer::Find();

	// スコアとタイマーをLCDから浮かび上がらせる
	CScoreFloat::Create(CScore::Find(), CStage::Find());
	CTimerFloat::Create(m_pTimer, CStage::Find());

	// kcalの影をLCDに生成
	CObject2DLcd::Info kcalInfo = {};
	kcalInfo.pos = KCAL_POS;
	kcalInfo.size = KCAL_SIZE;
	kcalInfo.texturePath = KCAL_TEXTURE;
	CObject2DLcd *pKcalShadow = CObject2DLcd::Create(kcalInfo);		// LCD上のkcal (影)
	if (pKcalShadow != nullptr) pKcalShadow->SetAlpha(KCAL_SHADOW_ALPHA);

	// kcalをLCDから浮かび上がらせる
	CStagePolygon3DByLcd::LCD kcalLcd = {};
	kcalLcd.pos = KCAL_POS;
	kcalLcd.size = KCAL_SIZE;
	kcalLcd.lcdSize = SCREEN_SIZE;
	m_pKcalFloat = CStagePolygon3DByLcd::Create(kcalLcd, KCAL_HEIGHT, KCAL_ROT, CStage::Find());
	if (m_pKcalFloat != nullptr)
	{ // テクスチャと影を設定
		m_pKcalFloat->BindTexture(CServiceLocator::GetTexture()->Register(KCAL_TEXTURE));
		m_pKcalFloat->SetShadow(pKcalShadow);
	}

	// ゲームルールの生成 (上で生成したカメラやプレイヤー等を参照するため、この位置で行う)
	const CGameRule::RULE rule = (pGame->GetGameSetting() != nullptr) ? pGame->GetGameSetting()->rule : CGameSetting().rule;		// 設定が無い場合はデフォルトのルール
	m_pRule.reset(CGameRule::Create(pGame, rule));
	if (m_pRule == nullptr)
	{ // 生成に失敗した場合、以降の処理を行わない
		assert("ゲームルールの生成に失敗しました。" == nullptr);
		return;
	}
	
	// カーソル生成 (ルールが生成したCMealManagerを参照する)
	CCursor::Create(CObject::FindAnyObjectByType<CPlayer>(),
		CObject::FindAnyObjectByType<CMealManager>(),
		*CObject::FindAnyObjectByType<CStage>()->GetSize());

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

	CCameraHolder *pHolder = pGame->GetCameraHolder();		// カメラホルダー
	CCamera *pFocus = pHolder->GetFocus();					// フォーカス中のカメラ
	CCamera *pPlayerCam = pHolder->GetCamera(static_cast<int>(CGame::CAMERA::PLAYER));		// プレイヤーカメラ

	if (pFocus != pPlayerCam)
	{ // フォーカスがプレイヤーカメラでなければ、フォーカスを移す
		CCameraTransition::Create(pHolder, pFocus, pPlayerCam, CAMERA_TRANSITION_FOCUS_TO_PLAYER);
	}

	// BGM再生
	CServiceLocator::GetSound()->Play(CSound::LABEL::BGM_INGAME);
}

//==================================================================================
// --- インゲームの更新処理 ---
//==================================================================================
void CGameInGame::OnUpdate(CGame *pGame)
{ // null参照防止
	if (m_pTimer == nullptr) return;

	if (m_pTimer->GetTimer() <= 0)
	{ // 時間切れになったらEndingに移行
		m_pMachine->ChangeState(std::move(std::make_unique<CGameEnding>()));
	}
}

//==================================================================================
// --- インゲームの終了処理 ---
//==================================================================================
void CGameInGame::OnExit(CGame *pGame)
{
	// タイマーの参照を解除 (破棄はオブジェクト管理側で行う)
	m_pTimer = nullptr;

	if (m_pRule != nullptr)
	{ // ゲームルールの破棄
		m_pRule->Uninit(pGame);
		m_pRule.reset();
	}

	if (CScoreFloat *pScoreFloat = CObject::FindAnyObjectByType<CScoreFloat>(CScoreFloat::GetDefaultPriority()))
	{ // 浮かび上がるスコアを沈ませる (沈みきったらLCD側の表示に戻る)
		pScoreFloat->Despawn();
	}

	if (CTimerFloat *pTimerFloat = CObject::FindAnyObjectByType<CTimerFloat>(CTimerFloat::GetDefaultPriority()))
	{ // 浮かび上がるタイマーを沈ませる (沈みきったらLCD側の表示に戻る)
		pTimerFloat->Despawn();
	}

	if (m_pKcalFloat != nullptr)
	{ // 浮かび上がるkcalを沈ませる (沈みきったらLCD側の影ごと消える)
		m_pKcalFloat->Despawn();
		m_pKcalFloat = nullptr;
	}

	if (CCursor *pCursor = CObject::FindAnyObjectByType<CCursor>(CCursor::GetDefaultPriority()))
	{ // プレイヤーの矢印を破棄
		pCursor->Uninit();
	}

	if (CDashedLine *pDashedLine = CObject::FindAnyObjectByType<CDashedLine>(CDashedLine::GetDefaultPriority()))
	{ // プレイヤーの破線を破棄
		pDashedLine->Uninit();
	}
}
