//==================================================================================
// 
// タイトルの入力待ちステートのソースファイル [titlePressEnter.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/21
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "title/state/titlePressEnter.h"
#include "object/2d/object2DLcd.h"
#include "lcd/titleLogo.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "input/inputKeyboard.h"
#include "input/joypad.h"
#include "render/texture.h"
#include "scene/gameSetting.h"
#include "sound/sound.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view TITLE_LOGO_PATH = "data/TEXTURE/title_logo.png";	// タイトルロゴ
	const Vector3 TITLE_LOGO_POS = Vector3(640.0f, 290.0f, 0.0f);	// タイトルロゴの位置
	const Vector2 TITLE_LOGO_SIZE = Vector2(650.0f, 550.0f);		// タイトルロゴのサイズ
	constexpr int TITLE_LOGO_FADE_FRAME = 30;		// タイトルロゴが不透明になるまでのフレーム
	constexpr int BLINK_FRAME_AFTER_ENTER = 120;	// Enter押下後の点滅フレーム
	constexpr float BG_ALPHA_INCREASE_SPD = 0.05f;	// ゲーム遷移用背景のα値の増加速度
	constexpr std::string_view PRESS_ENTER_PATH = "data/TEXTURE/pressEnter.png";	// 「PRESS ENTER」
	constexpr float PRESS_ENTER_BLINK_SPD = 0.05f;		// 「PRESS ENTER」の点滅速度
	constexpr float PRESS_ENTER_BLINK_SPD_AFTER_ENTER = 0.35f;				// Enter押下後の「PRESS ENTER」の点滅速度
	const Vector3 PRESS_ENTER_POS = Vector3(SCREEN_MIDDLE.x, 610.0f, 0.0f);	// 「PRESS ENTER」の位置
	const Vector2 PRESS_ENTER_SIZE = Vector2(300.0f, 50.0f);				// 「PRESS ENTER」のサイズ
}

//==================================================================================
// --- 入力待ちの開始処理 ---
//==================================================================================
void CTitlePressEnter::OnEnter(CTitle *pTitle)
{ // タイトルロゴをタブレット画面に表示
	CTitleLogo::Create(TITLE_LOGO_POS, TITLE_LOGO_SIZE, TITLE_LOGO_FADE_FRAME)->BindTexture(CServiceLocator::GetTexture()->Register(TITLE_LOGO_PATH));

	// 「PRESS ENTER」をタブレット画面に表示
	m_pPressEnter = CObject2DLcd::Create(PRESS_ENTER_POS, PRESS_ENTER_SIZE);
	m_fBlinkCounter = 0.0f;
	m_pPressEnter->BindTexture(CServiceLocator::GetTexture()->Register(PRESS_ENTER_PATH));

	// ゲーム遷移時の背景と同系色のポリゴンを透明で生成
	m_pGameBg = CObject2DLcd::Create(SCREEN_MIDDLE, SCREEN_SIZE);
	m_pGameBg->SetAlpha(0.0f);
}

//==================================================================================
// --- 入力待ちの更新処理 ---
//==================================================================================
void CTitlePressEnter::OnUpdate(CTitle *pTitle)
{
	if (m_bWasEnter == true)
	{ // 既にEnterを押されていたら
		if (m_nCountBlinkAfterEnter < BLINK_FRAME_AFTER_ENTER)
		{ // 「PRESS ENTER」を高速で点滅させる
			m_fBlinkCounter += PRESS_ENTER_BLINK_SPD_AFTER_ENTER;
			if (m_pPressEnter != nullptr) m_pPressEnter->SetAlpha((sinf(m_fBlinkCounter) * 0.5f) + 0.5f);

			m_nCountBlinkAfterEnter++;
		}
		else if(m_pGameBg != nullptr)
		{ // ゲーム遷移用背景のα値を上げる
			m_pGameBg->SetAlpha(m_fGameBgAlpha);
			m_fGameBgAlpha += BG_ALPHA_INCREASE_SPD;
			if (m_pGameBg->GetAlpha() >= 1.0f)
			{ // 背景が不透明になったら遷移
				StartGame();
			}
		}
		return;
	}

	CInputKeyboard *pKeyboard = CServiceLocator::GetInputKeyboard();
	CJoypad *pJoypad = CServiceLocator::GetJoypad();

	// 「PRESS ENTER」を点滅させる
	m_fBlinkCounter += PRESS_ENTER_BLINK_SPD;
	if (m_pPressEnter != nullptr) m_pPressEnter->SetAlpha((sinf(m_fBlinkCounter) * 0.5f) + 0.5f);

	if ((pKeyboard->GetTrigger(DIK_RETURN)
		|| pJoypad->GetTrigger(CJoypad::KEY::A)
		|| pJoypad->GetTrigger(CJoypad::KEY::START))
		&& CManager::GetInstance()->IsTransition() == false)
	{ // 遷移中でなく、Enterを押されたらゲームを開始
		m_bWasEnter = true;
	}
}

//==================================================================================
// --- 入力待ちの終了処理 ---
//==================================================================================
void CTitlePressEnter::OnExit(CTitle *pTitle)
{ // 「PRESS ENTER」を破棄
	CObject::SafeUninit(m_pPressEnter);
}

//==================================================================================
// --- ゲーム開始処理 ---
//==================================================================================
void CTitlePressEnter::StartGame(void)
{
	CServiceLocator::GetSound()->Play(CSound::LABEL::SE_BITE);

	// ゲームシーンの設定を作成して遷移 (TODO : ルール選択の結果を反映する)
	auto pSetting = std::make_unique<CGameSetting>();
#ifdef _DEBUG
	CInputKeyboard *pKeyboard = CServiceLocator::GetInputKeyboard();
	if (pKeyboard->GetPress(DIK_1)) pSetting->rule = CGameRule::RULE::CONVEYOR;
	else if (pKeyboard->GetPress(DIK_2)) pSetting->rule = CGameRule::RULE::POOL;
	else pSetting->rule = CGameRule::RULE::POOL;
#else
	pSetting->rule = CGameRule::RULE::CONVEYOR;
#endif
	CManager::GetInstance()->SetMode(CScene::MODE::GAME, std::move(pSetting));
}
