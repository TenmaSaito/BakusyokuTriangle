//==================================================================================
// 
// タイトルのイントロステートのソースファイル [titleIntroduce.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/21
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "title/state/titleIntroduce.h"
#include "core/defaultScriptLoader.h"
#include "core/serviceLocator.h"
#include "render/texture.h"
#include "lcd/appIcon.h"
#include "lcd/lcdScaleUp.h"
#include "scene/title.h"
#include "title/state/titlePressEnter.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view APP_ICON_PATH = "data/TEXTURE/tablet/app_icon.png";			// アプリアイコンのテクスチャ
	const Vector3 APP_ICON_POS = Vector3(SCREEN_MIDDLE.x, SCREEN_SIZE.y * 0.75f, 0.0f);		// アプリアイコンの位置
	const Vector2 APP_ICON_SIZE = VECTOR2_ONE * 100.0f;		// アプリアイコンのサイズ
	constexpr int APP_ICON_CLICK_FRAME = 60;				// アプリアイコンをクリックするまでのフレーム
	constexpr int OPEN_APP_WINDOW_FRAME = APP_ICON_CLICK_FRAME + 30;		// アプリを開くまでのフレーム
	constexpr int SCALING_FRAME = 15;		// 背景のスケーリングにかかるフレーム
}

//==================================================================================
// --- イントロの開始処理 ---
//==================================================================================
void CTitleIntroduce::OnEnter(CTitle *pTitle)
{ // アプリアイコン作成
	m_pAppIcon = CAppIcon::Create(APP_ICON_POS, APP_ICON_SIZE);
	m_pAppIcon->BindTexture(CServiceLocator::GetTexture()->Register(APP_ICON_PATH));
}

//==================================================================================
// --- イントロの更新処理 ---
//==================================================================================
void CTitleIntroduce::OnUpdate(CTitle *pTitle)
{
	if (m_nCounterFrame == APP_ICON_CLICK_FRAME)
	{ // 指定フレーム経ったら、アプリアイコンをクリック
		m_pAppIcon->Click();
	}
	else if (m_nCounterFrame == OPEN_APP_WINDOW_FRAME)
	{ // 拡大するアプリの背景を作成
		m_pLcdScaleUp = CLcdScaleUp::Create(SCREEN_MIDDLE, SCREEN_SIZE, SCALING_FRAME);
		m_pLcdScaleUp->SetColor(Color(0.5f, 0.5f, 0.7f, 1.0f));
	}
	else if (m_pLcdScaleUp != nullptr && m_pLcdScaleUp->IsFinish())
	{ // 拡大が終了したら
		m_pMachine->ChangeState(std::make_unique<CTitlePressEnter>());
	}

	m_nCounterFrame++;
}

//==================================================================================
// --- イントロの終了処理 ---
//==================================================================================
void CTitleIntroduce::OnExit(CTitle *pTitle)
{
}
