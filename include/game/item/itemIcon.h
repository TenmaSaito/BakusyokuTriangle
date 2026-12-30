//==================================================================================
// 
// アイテムアイコンクラスのヘッダーファイル [itemIcon.h]
// Author : TENMA SAITO
// Date   : 2026/12/12
// 
//==================================================================================
#ifndef _ITEM_ICON_H_		// インクルードガード
#define _ITEM_ICON_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/2d/object2DLcd.h"
#include "game/item/item.h"

//**********************************************************************************
// *** アイテムアイコンクラス ***
//**********************************************************************************
class CItemIcon : public CObject2DLcd
{
public:
	CItemIcon(const int nPriority = CObject2DLcd::GetDefaultPriority());
	~CItemIcon();

	static CItemIcon *Create(const Vector3 &pos, CItem::TYPE type);

	HRESULT Init(const Vector3 &pos, CItem::TYPE type);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
};
#endif
