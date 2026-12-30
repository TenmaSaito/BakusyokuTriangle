//==================================================================================
// 
// ランキングのタイトル遷移ステートのヘッダーファイル [rankingReturnTitle.h]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
#ifndef _RANKING_RETURN_TITLE_H_		// インクルードガード
#define _RANKING_RETURN_TITLE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "ranking/state/rankingState.h"

//**********************************************************************************
// *** ランキングのタイトル遷移処理クラス ***
//**********************************************************************************
class CRankingReturnTitle : public CRankingState
{
protected:
	void OnEnter(CRanking *pRanking) override;
	void OnUpdate(CRanking *pRanking) override;
	void OnExit(CRanking *pRanking) override;
};
#endif
