//==================================================================================
// 
// LCD用アプリアイコンクラスのヘッダーファイル [appIcon.h]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
#ifndef _APP_ICON_H_		// インクルードガード
#define _APP_ICON_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/2d/object2DLcd.h"

//**********************************************************************************
// *** LCD用アプリアイコンクラス ***
//**********************************************************************************
class CAppIcon : public CObject2DLcd
{
public:
	CAppIcon(const int nPriority = CObject2DLcd::GetDefaultPriority());
	~CAppIcon();

	static CAppIcon *Create(const Vector3 &pos, const Vector2 &size);

	HRESULT Init(const Vector3 &pos, const Vector2 &size);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	void Click(void);
	bool IsScaling(void) const { return m_bIsScaling; }

private:
	Vector2 m_defSize = VECTOR2_NULL;		// デフォルトサイズ
	float m_fCosScale = 0.0f;		// スケーリング用の角度
	bool m_bIsScaling = false;		// スケーリングを行うか
};
#endif
