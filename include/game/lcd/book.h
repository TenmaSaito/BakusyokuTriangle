//==================================================================================
// 
// LCD用本クラスのヘッダーファイル [book.h]
// Author : TENMA SAITO
// Date   : 2026/12/15
// 
//==================================================================================
#ifndef _BOOK_H_		// インクルードガード
#define _BOOK_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/2d/object2DLcd.h"

//**********************************************************************************
// *** LCD用本クラス ***
//**********************************************************************************
class CBook : public CObject2DLcd
{
public:
	CBook(const int nPriority = CObject2DLcd::GetDefaultPriority());
	~CBook();

	static CBook *Create(const Vector3 &pos, const Vector2 &size);

	HRESULT Init(const Vector3 &pos, const Vector2 &size);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
};
#endif
