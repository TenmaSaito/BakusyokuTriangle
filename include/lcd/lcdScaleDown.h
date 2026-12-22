//==================================================================================
// 
// LCD用縮小オブジェクトクラスのヘッダーファイル [lcdScaleDown.h]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
#ifndef _LCD_SCALE_DOWN_H_		// インクルードガード
#define _LCD_SCALE_DOWN_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/2d/object2DLcd.h"

//**********************************************************************************
// *** LCD用縮小オブジェクトクラス ***
//**********************************************************************************
class CLcdScaleDown : public CObject2DLcd
{
public:
	CLcdScaleDown(const int nPriority = CObject2DLcd::GetDefaultPriority());
	~CLcdScaleDown();

	static CLcdScaleDown *Create(const Vector3 &pos, const Vector2 &startSize, const int nFrame);

	HRESULT Init(const Vector3 &pos, const Vector2 &startSize, const int nFrame);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	bool IsFinish(void) const { return m_nCounter >= m_nFrame; }

private:
	Vector2 m_startSize = VECTOR2_NULL;		// 開始サイズ
	int m_nFrame = 0;	// 縮小にかかるフレーム数
	int m_nCounter = 0;	// 経過フレーム数
};
#endif
