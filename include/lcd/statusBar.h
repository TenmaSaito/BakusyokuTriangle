//==================================================================================
// 
// LCD用ステータスバークラスのヘッダーファイル [statusBar.h]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
#ifndef _STATUS_BAR_H_		// インクルードガード
#define _STATUS_BAR_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/2d/object2DLcd.h"

//**********************************************************************************
// *** LCD用ステータスバークラス ***
//**********************************************************************************
class CStatusBar : public CObject2DLcd
{
public:
	CStatusBar(const int nPriority = LCD_STATUSBAR_PRIORITY);
	~CStatusBar();

	static CStatusBar *Create(const Vector3 &pos, const Vector2 &size);

	HRESULT Init(const Vector3 &pos, const Vector2 &size);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	static constexpr int GetDefaultPriority(void) { return LCD_STATUSBAR_PRIORITY; }	// 既定の優先順位を取得
};
#endif
