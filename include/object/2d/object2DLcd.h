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
	CObject2DLcd(const int nPriority = CObject2D::GetDefaultPriority());
	~CObject2DLcd();

	static CObject2DLcd *Create(const Vector3 &pos, const Vector2 &size);
	static CObject2DLcd *Create(const Info &info);

	HRESULT Init(void);
	HRESULT Init(const Vector3 &pos, const Vector2 &size);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
};
#endif
