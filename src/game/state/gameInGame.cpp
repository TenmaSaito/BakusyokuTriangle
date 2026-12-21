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
#include "scene/gameSetting.h"
#include "game/stage/stage.h"
#include "game/lcd/cursor.h"
#include "game/item/mealManager.h"
#include "game/player/player.h"
#include "effect/screenEffect.h"
#include "core/serviceLocator.h"
#include "core/serviceLocator.h"
#include "sound/sound.h"
#include "scene/game.h"
#include "render/texture.h"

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
}

//==================================================================================
// --- インゲームの開始処理 ---
//==================================================================================
void CGameInGame::OnEnter(CGame *pGame)
{ 
	// スクリーンエフェクト生成
	CScreenEffect::Create(DAMAGE_FLASH_COLOR, DAMAGE_FLASH_FRAME);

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

	// BGM再生
	CServiceLocator::GetSound()->Play(CSound::LABEL::BGM_INGAME);
}

//==================================================================================
// --- インゲームの更新処理 ---
//==================================================================================
void CGameInGame::OnUpdate(CGame *pGame)
{
}

//==================================================================================
// --- インゲームの終了処理 ---
//==================================================================================
void CGameInGame::OnExit(CGame *pGame)
{ // ゲームルールの破棄
	if (m_pRule != nullptr)
	{
		m_pRule->Uninit(pGame);
		m_pRule.reset();
	}
}
