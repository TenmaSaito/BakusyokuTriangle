//==================================================================================
//
// サーバー情報ブロック処理クラスのヘッダーファイル [serverBlockHandler.h]
// Author : TENMA SAITO
// Date   : 2026/12/21
//
//==================================================================================
#ifndef _SERVER_BLOCK_HANDLER_H_		// インクルードガード
#define _SERVER_BLOCK_HANDLER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "core/scriptBlockHandler.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CRankingClient;

//**********************************************************************************
// *** サーバー情報ブロック処理クラス (SERVERSET ～ END_SERVERSET) ***
//**********************************************************************************
class CServerBlockHandler : public IScriptBlockHandler
{
public:
	CServerBlockHandler(std::unique_ptr<CRankingClient> &rpClient);
	~CServerBlockHandler() override;

	bool IsBegin(std::string_view cleanLine) const override;
	bool IsEnd(std::string_view cleanLine) const override;

	void OnBegin(void) override;
	void ReadLine(std::string_view cleanLine) override;
	void OnEnd(void) override;

private:
	std::unique_ptr<CRankingClient> &m_rpRankingClient;		// 生成先
	std::string m_sIPAddress;		// 接続先のIPアドレス
	u_short m_nPortID = 0;			// 接続先のポート番号
};
#endif
