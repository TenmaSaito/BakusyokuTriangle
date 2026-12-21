//==================================================================================
//
// ランキングサーバー接続情報スクリプト読み込みクラスのヘッダーファイル [rankingServerLoader.h]
// Author : TENMA SAITO
// Date   : 2026/12/21
//
//==================================================================================
#ifndef _RANKING_SERVER_LOADER_H_		// インクルードガード
#define _RANKING_SERVER_LOADER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "core/defaultScriptLoader.h"
#include "network/serverBlockHandler.h"

//**********************************************************************************
// *** ランキングサーバー接続情報スクリプト読み込みクラス ***
//**********************************************************************************
class CRankingServerLoader : public CDefaultScriptLoader
{
public:
	CRankingServerLoader(std::unique_ptr<CRankingClient> &rpRankingClient);
	~CRankingServerLoader() override;

	HRESULT Load(std::string_view path) override;
private:
	std::unique_ptr<CRankingClient> &m_rpRankingClient;		// 生成先のランキングクライアント
};
#endif
