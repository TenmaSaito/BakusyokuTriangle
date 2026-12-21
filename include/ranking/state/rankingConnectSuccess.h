//==================================================================================
// 
// ランキングの接続成功ステートのヘッダーファイル [rankingConnectSuccess.h]
// Author : TENMA SAITO
// Date   : 2026/12/21
// 
//==================================================================================
#ifndef _RANKING_CONNECT_SUCCESS_H_		// インクルードガード
#define _RANKING_CONNECT_SUCCESS_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "ranking/state/rankingState.h"

//**********************************************************************************
// *** ランキングの接続成功処理クラス ***
//**********************************************************************************
class CRankingConnectSuccess : public CRankingState
{
protected:
	void OnEnter(CRanking *pRanking) override;
	void OnUpdate(CRanking *pRanking) override;
	void OnExit(CRanking *pRanking) override;
};
#endif
