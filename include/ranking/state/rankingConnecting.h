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
#include <atomic>
#include <thread>

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CRankingClient;

//**********************************************************************************
// *** ランキングの接続中処理クラス ***
//**********************************************************************************
class CRankingConnecting : public CRankingState
{
protected:
	void OnEnter(CRanking *pRanking) override;
	void OnUpdate(CRanking *pRanking) override;
	void OnExit(CRanking *pRanking) override;
	void TryServerConnection(CRanking *pRanking);

private:
	std::unique_ptr<CRankingClient> m_pRankingClient;		// ランキングサーバーの接続用クライアント
	std::thread m_thServerConnection;						// サーバー接続スレッド
	std::atomic_bool m_bSuccessConnected = false;			// 正しく接続できたか
	std::atomic_bool m_bFinished = false;	// 処理が終了したか
	int m_nCounterFrame = 0;				// フレームカウント
};
#endif
