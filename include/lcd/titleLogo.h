//==================================================================================
// 
// LCD用タイトルロゴクラスのヘッダーファイル [titleLogo.h]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
#ifndef _TITLE_LOGO_H_		// インクルードガード
#define _TITLE_LOGO_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/2d/object2DLcd.h"

//**********************************************************************************
// *** LCD用タイトルロゴクラス ***
//**********************************************************************************
class CTitleLogo : public CObject2DLcd
{
public:
	CTitleLogo(const int nPriority = CObject2DLcd::GetDefaultPriority());
	~CTitleLogo();

	static CTitleLogo *Create(const Vector3 &pos, const Vector2 &size, const int nFrame);

	HRESULT Init(const Vector3 &pos, const Vector2 &size, const int nFrame);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	bool IsFinish(void) const { return m_nCounter >= m_nFrame; }

private:
	int m_nFrame = 0;		// 不透明になるまでのフレーム数
	int m_nCounter = 0;		// 経過フレーム数
};
#endif
