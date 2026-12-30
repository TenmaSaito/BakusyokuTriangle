//==================================================================================
// 
// ランキングの接続失敗ステートのソースファイル [rankingConnectFailed.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/21
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "ranking/state/rankingConnectFailed.h"
#include "ranking/state/rankingEnding.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "input/inputKeyboard.h"
#include "input/joypad.h"
#include "scene/ranking.h"

//==================================================================================
// --- 接続失敗の開始処理 ---
//==================================================================================
void CRankingConnectFailed::OnEnter(CRanking *pRanking)
{
}

//==================================================================================
// --- 接続失敗の更新処理 ---
//==================================================================================
void CRankingConnectFailed::OnUpdate(CRanking *pRanking)
{
	CInputKeyboard *pKeyboard = CServiceLocator::GetInputKeyboard();
	CJoypad *pJoypad = CServiceLocator::GetJoypad();

	if ((pKeyboard->GetTrigger(DIK_RETURN)
		|| pJoypad->GetTrigger(CJoypad::KEY::A)
		|| pJoypad->GetTrigger(CJoypad::KEY::START))
		&& CManager::GetInstance()->IsTransition() == false)
	{ // 遷移中でなく、Enterが押されたら終了演出へ
		m_pMachine->ChangeState(std::make_unique<CRankingEnding>());
	}
}

//==================================================================================
// --- 接続失敗の終了処理 ---
//==================================================================================
void CRankingConnectFailed::OnExit(CRanking *pRanking)
{
}
