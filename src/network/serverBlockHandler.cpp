//==================================================================================
//
// サーバー情報ブロック処理クラスのソースファイル [serverBlockHandler.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/21
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "network/serverBlockHandler.h"
#include "network/rankingClient.h"
#include "util/stringUtil.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view SERVER_BEGIN = "SERVERSET";
	constexpr std::string_view SERVER_END = "END_SERVERSET";
	constexpr std::string_view SET_IP_ADDRESS = "IP_ADDRESS = ";		// IPアドレス
	constexpr std::string_view SET_PORT = "PORT = ";					// ポート番号
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CServerBlockHandler::CServerBlockHandler(std::unique_ptr<CRankingClient> &rpRankingClient) : m_rpRankingClient(rpRankingClient)
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CServerBlockHandler::~CServerBlockHandler()
{
}

//==================================================================================
// --- ブロック開始判定 ---
//==================================================================================
bool CServerBlockHandler::IsBegin(std::string_view cleanLine) const
{
	return cleanLine == SERVER_BEGIN;
}

//==================================================================================
// --- ブロック終了判定 ---
//==================================================================================
bool CServerBlockHandler::IsEnd(std::string_view cleanLine) const
{
	return cleanLine == SERVER_END;
}

//==================================================================================
// --- ブロック開始時の処理 ---
//==================================================================================
void CServerBlockHandler::OnBegin(void)
{ // 前のブロックで読み込んだ値をリセット
	m_sIPAddress.clear();
	m_nPortID = 0;
}

//==================================================================================
// --- ブロック内の一行の読み込み処理 ---
//==================================================================================
void CServerBlockHandler::ReadLine(std::string_view cleanLine)
{
	if (auto value = StringUtil::GetValue(cleanLine, SET_IP_ADDRESS))
	{ // IPアドレスの情報だった場合、読み込み
		m_sIPAddress = *value;
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_PORT))
	{ // ポート番号の情報だった場合、読み込み
		m_nPortID = static_cast<u_short>(StringUtil::ToInt(*value));
	}
}

//==================================================================================
// --- ブロック終了時の処理 ---
//==================================================================================
void CServerBlockHandler::OnEnd(void)
{ // 読み込んだサーバー情報を元に、ランキングクライアントを生成
	m_rpRankingClient = std::make_unique<CRankingClient>();
	if (FAILED(m_rpRankingClient->Init(m_sIPAddress, m_nPortID)))
	{ // 接続失敗時はnullに戻す
		m_rpRankingClient->Uninit();
		m_rpRankingClient = nullptr;
	}
}
