//==================================================================================
// 
// LCD描画用2Dオブジェクトクラスのヘッダーファイル [object2DLcd.h]
// Author : TENMA SAITO
// Date   : 2026/12/12
// 
//==================================================================================
#ifndef _OBJECT2D_LCD_H_		// インクルードガード
#define _OBJECT2D_LCD_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/2d/object2D.h"

//**********************************************************************************
// *** LCD描画用オブジェクト2Dクラス ***
//**********************************************************************************
class CObject2DLcd : public CObject2D
{
public:
	CObject2DLcd(const int nPriority = LCD_OBJ_PRIORITY);
	~CObject2DLcd();

	static CObject2DLcd *Create(const Vector3 &pos, const Vector2 &size);
	static CObject2DLcd *Create(const Info &info);

	HRESULT Init(void);
	HRESULT Init(const Vector3 &pos, const Vector2 &size);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	static constexpr int GetDefaultPriority(void) { return LCD_OBJ_PRIORITY; }	// 既定の優先順位を取得

protected:
	// LCD内の優先順位 (下に行くほど手前に描画)
	static constexpr int LCD_BG_PRIORITY = DEFAULT_BG_PRIORITY;			// 背景の優先順位
	static constexpr int LCD_OBJ_PRIORITY = DEFAULT_2DUI_PRIORITY;		// 基本の優先順位
	static constexpr int LCD_STATUSBAR_PRIORITY = FRONT_2DUI_PRIORITY;	// ステータスバーの優先順位
	static constexpr int LCD_NOTIFY_PRIORITY = TOP_2DUI_PRIORITY;		// プッシュ通知の優先順位
};
#endif
