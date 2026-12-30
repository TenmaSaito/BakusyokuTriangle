//==================================================================================
//
// 汎用スクリプト読み込みクラスのヘッダーファイル [defaultScriptLoader.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _DEFAULT_SCRIPT_LOADER_H_		// インクルードガード
#define _DEFAULT_SCRIPT_LOADER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/script.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class IScriptBlockHandler;

//**********************************************************************************
// *** 汎用スクリプト読み込みクラス ***
//**********************************************************************************
class CDefaultScriptLoader : public CScript
{
public:
	CDefaultScriptLoader();
	~CDefaultScriptLoader() override;

	HRESULT Load(std::string_view path) override;
	void AddHandler(std::unique_ptr<IScriptBlockHandler> pHandler);

private:
	std::vector<std::unique_ptr<IScriptBlockHandler>> m_vpHandler;		// スクリプト読み込みインターフェース
};
#endif
