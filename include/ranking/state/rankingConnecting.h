//==================================================================================
// 
// ランキングの接続中ステートのヘッダーファイル [rankingConnecting.h]
// Author : TENMA SAITO
// Date   : 2026/12/21
// 
//==================================================================================
#ifndef _RANKING_CONNECTING_H_		// インクルードガード
#define _RANKING_CONNECTING_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "ranking/state/rankingState.h"

//**********************************************************************************
// *** ランキングの接続中処理クラス ***
//**********************************************************************************
class CRankingConnecting : public CRankingState
{
protected:
	void OnEnter(CRanking *pRanking) override;
	void OnUpdate(CRanking *pRanking) override;
	void OnExit(CRanking *pRanking) override;
};
#endif
