//==================================================================================
//
// LCD背景設置ブロック処理クラスのヘッダーファイル [lcdBackgroundBlockHandler.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _LCD_BACKGROUND_BLOCK_HANDLER_H_		// インクルードガード
#define _LCD_BACKGROUND_BLOCK_HANDLER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "core/scriptBlockHandler.h"

//**********************************************************************************
// *** LCD背景設置ブロック処理クラス (LCDBGSET ～ END_LCDBGSET) ***
//**********************************************************************************
class CLcdBackgroundBlockHandler : public IScriptBlockHandler
{
public:
	CLcdBackgroundBlockHandler();
	~CLcdBackgroundBlockHandler() override;

	bool IsBegin(std::string_view cleanLine) const override;
	bool IsEnd(std::string_view cleanLine) const override;

	void OnBegin(void) override;
	void ReadLine(std::string_view cleanLine) override;
	void OnEnd(void) override;

private:
	std::string m_sTexturePath;			// テクスチャのパス
};
#endif
