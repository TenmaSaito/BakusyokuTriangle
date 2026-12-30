//==================================================================================
// 
// ランキングの終了演出ステートのソースファイル [rankingEnding.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/23
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "ranking/state/rankingEnding.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "lcd/lcdScaleDown.h"
#include "scene/ranking.h"
#include "sound/sound.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr int SCALING_FRAME = 15;		// 背景の縮小にかかるフレーム
}

//==================================================================================
// --- 終了演出の開始処理 ---
//==================================================================================
void CRankingEnding::OnEnter(CRanking *pRanking)
{ // BGM停止
	CServiceLocator::GetSound()->Stop(CSound::LABEL::BGM_RESULT);

	CObject2DLcd *pBg = GetBg(pRanking);				// シーンの背景
	CObject2DLcd *pPreTitle = GetPreTitle(pRanking);	// タイトル画面の事前表示
	if (pBg == nullptr) return;

	// 破棄する前に背景の情報を控える
	const Vector3 pos = pBg->GetPosition();
	const Vector2 size = pBg->GetSize();
	const Color color = pBg->GetColor();

	// 背景を破棄し、タイトル画面の事前表示を有効にする
	pBg->Uninit();
	pPreTitle->SetDisp(true);

	// 同じ見た目の縮小する背景に差し替える
	m_pLcdScaleDown = CLcdScaleDown::Create(pos, size, SCALING_FRAME);
	if (m_pLcdScaleDown != nullptr) m_pLcdScaleDown->SetColor(color);
}

//==================================================================================
// --- 終了演出の更新処理 ---
//==================================================================================
void CRankingEnding::OnUpdate(CRanking *pRanking)
{ // 縮小が終わるまで待機
	if (m_pLcdScaleDown != nullptr && m_pLcdScaleDown->IsFinish() == false) return;

	// タイトルへ遷移 (シーンごと破棄されるため、この後に処理を書かない)
	CManager::GetInstance()->SetMode(CScene::MODE::TITLE);
}

//==================================================================================
// --- 終了演出の終了処理 ---
//==================================================================================
void CRankingEnding::OnExit(CRanking *pRanking)
{
}
