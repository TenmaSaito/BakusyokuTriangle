//==================================================================================
// 
// ランキングの接続中ステートのソースファイル [rankingConnecting.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/21
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "ranking/state/rankingConnecting.h"
#include "ranking/state/rankingConnectSuccess.h"
#include "ranking/state/rankingConnectFailed.h"
#include "network/rankingServerLoader.h"
#include "network/rankingClient.h"
#include "lcd/pushNotification.h"
#include "scene/rankingSetting.h"
#include "scene/ranking.h"
#include "util/util.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	std::string_view SERVER_SETTING_PATH = "data/SCRIPT/rankingServer.ini";		// サーバー接続設定のスクリプトパス
	constexpr int CONNECTION_WAIT_FRAME = 120;		// 接続待機フレーム
}

//==================================================================================
// --- 接続中の開始処理 ---
//==================================================================================
void CRankingConnecting::OnEnter(CRanking *pRanking)
{ // 接続中の通知を生成
	CPushNotification::Create(CPushNotification::NOTIFY::CONNECTING,
		Vector3(SCREEN_MIDDLE.x, -80.0f, 0.0f),
		Vector2(850.0f, 160.0f),
		220.0f);

	// 接続中はシーンを切り替えられないようにする
	SetConnecting(pRanking, true);

	// サーバー接続開始
	std::thread serverConnection(&CRankingConnecting::TryServerConnection, this, pRanking);
	m_thServerConnection = std::move(serverConnection);
}

//==================================================================================
// --- 接続中の更新処理 ---
//==================================================================================
void CRankingConnecting::OnUpdate(CRanking *pRanking)
{
	if (m_nCounterFrame >= CONNECTION_WAIT_FRAME
		&& m_thServerConnection.joinable()
		&& m_bFinished.load() == true)
	{ // サーバー接続が終了した場合、スレッド終了を待機
		m_thServerConnection.join();
		if (m_bSuccessConnected.load() == true)
		{ // 接続に成功していれば
			m_pMachine->ChangeState(std::make_unique<CRankingConnectSuccess>());
		}
		else
		{ // 接続に失敗していたら
			m_pMachine->ChangeState(std::make_unique<CRankingConnectFailed>());
		}
	}
	else if (CObject2DLcd *pBg = GetBg(pRanking); pBg != nullptr)
	{ // シーンの背景のα値増加 (接続が長引いても1.0fを超えないようにする)
		pBg->SetAlpha((std::min)(static_cast<float>(m_nCounterFrame + 1) / static_cast<float>(CONNECTION_WAIT_FRAME), 1.0f));
	}

	m_nCounterFrame++;
}

//==================================================================================
// --- 接続中の終了処理 ---
//==================================================================================
void CRankingConnecting::OnExit(CRanking *pRanking)
{ // 接続中にシーンが切り替わった場合、スレッドの終了を待機 (待機せずに破棄するとabortするため)
	if (m_thServerConnection.joinable()) m_thServerConnection.join();

	// シーンを切り替えられるように戻す
	SetConnecting(pRanking, false);
}

//==================================================================================
// --- サーバー接続処理 ---
//==================================================================================
void CRankingConnecting::TryServerConnection(CRanking *pRanking)
{
	CRankingServerLoader loader(m_pRankingClient);		// サーバースクリプト読み込みクラス
	const CRankingSetting *pSetting = pRanking->GetRankingSetting();		// ランキングの設定
	Util::CScopeExit scopeExit{ [&] { m_bFinished.store(true); } };			// スコープを抜ける際の処理

	if (pSetting == nullptr)
	{ // 設定からスコアを取得できない場合、失敗扱い
		m_bSuccessConnected.store(false);
		return;
	}

	// スクリプト読み込み
	if (FAILED(loader.Load(SERVER_SETTING_PATH)))
	{ // 接続失敗
		m_bSuccessConnected.store(false);
		return;
	}

	// スコアを送信して、順位を受信する
	int nRank = UNRANKING;		// 順位
	if (m_pRankingClient->Send(pSetting->m_nScore, &nRank) == false)
	{ // 送受信失敗
		m_bSuccessConnected.store(false);
		return;
	}

	// 各順位のスコアを取得
	std::array<int, MAX_RANKING> aScore = {};		// スコア
	if (m_pRankingClient->Get(&aScore) == false)
	{ // 順位取得失敗
		m_bSuccessConnected.store(false);
		return;
	}

	// 各値を設定
	SetRank(pRanking, nRank);
	SetScore(pRanking, aScore);
	m_bSuccessConnected.store(true);
	return;
}
