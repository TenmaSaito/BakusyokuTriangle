//==================================================================================
//
// ランキングステートの基底クラスのヘッダーファイル [rankingState.h]
// Author : TENMA SAITO
// Date   : 2026/12/21
//
//==================================================================================
#ifndef _RANKING_STATE_H_		// インクルードガード
#define _RANKING_STATE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/state.h"
#include "network/protocol_ranking.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CRanking;
class CObject2DLcd;

//**********************************************************************************
// *** ランキングステートの基底クラス ***
//**********************************************************************************
class CRankingState : public IState<CRanking>
{
public:
	// 各ステートの状態
	enum class STATE
	{
		NONE = 0,			// 無し
		CONNECTING,			// サーバーに接続中
		CONNECT_SUCCESS,	// 接続成功
		CONNECT_FAILED,		// 接続失敗
		MAX
	};

	void SetRank(CRanking *pRanking, const int nRank);
	int GetRank(CRanking *pRanking) const;
	void SetScore(CRanking *pRanking, std::span<int, MAX_RANKING> aRanking);
	std::span<const int, MAX_RANKING> GetScore(CRanking *pRanking) const;
	void SetConnecting(CRanking *pRanking, const bool bConnecting);
	CObject2DLcd *GetBg(CRanking *pRanking);
	CObject2DLcd *GetPreTitle(CRanking *pRanking);
};
#endif
