//==================================================================================
// 
// LCD用背景クラスのヘッダーファイル [lcdBackground.h]
// Author : TENMA SAITO
// Date   : 2026/12/14
// 
//==================================================================================
#ifndef _LCD_BACKGROUND_H_		// インクルードガード
#define _LCD_BACKGROUND_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/2d/object2DLcd.h"

//**********************************************************************************
// *** LCD用背景クラス ***
//**********************************************************************************
class CLcdBackground : public CObject2DLcd
{
public:
	CLcdBackground(const int nPriority = DEFAULT_BG_PRIORITY);
	~CLcdBackground();

	static CLcdBackground *Create(std::string_view texturePath);

	HRESULT Init(std::string_view texturePath);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	static constexpr int GetDefaultPriority(void) { return DEFAULT_BG_PRIORITY; }	// 既定の優先順位を取得
};
#endif
