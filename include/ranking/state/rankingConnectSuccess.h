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
// *** 前方宣言 ***
//**********************************************************************************
class CScore;
class CObject2DLcd;

//**********************************************************************************
// *** ランキングの接続成功処理クラス ***
//**********************************************************************************
class CRankingConnectSuccess : public CRankingState
{
protected:
	void OnEnter(CRanking *pRanking) override;
	void OnUpdate(CRanking *pRanking) override;
	void OnExit(CRanking *pRanking) override;

private:
	CScore *m_pUserScore = nullptr;			// ユーザーの順位のスコア
	CObject2DLcd *m_pUserScoreUnit = nullptr;	// ユーザーの順位のスコアの単位
	int m_nCounterFrame = 0;				// フレームカウント
};
#endif
