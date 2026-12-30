//==================================================================================
// 
// ランキングの接続失敗ステートのヘッダーファイル [rankingConnectFailed.h]
// Author : TENMA SAITO
// Date   : 2026/12/21
// 
//==================================================================================
#ifndef _RANKING_CONNECT_FAILED_H_		// インクルードガード
#define _RANKING_CONNECT_FAILED_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "ranking/state/rankingState.h"

//**********************************************************************************
// *** ランキングの接続失敗処理クラス ***
//**********************************************************************************
class CRankingConnectFailed : public CRankingState
{
protected:
	void OnEnter(CRanking *pRanking) override;
	void OnUpdate(CRanking *pRanking) override;
	void OnExit(CRanking *pRanking) override;
};
#endif
