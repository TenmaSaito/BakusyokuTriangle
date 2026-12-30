//==================================================================================
// 
// LCD用拡大オブジェクトクラスのヘッダーファイル [lcdScaleUp.h]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
#ifndef _LCD_SCALE_UP_H_		// インクルードガード
#define _LCD_SCALE_UP_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/2d/object2DLcd.h"

//**********************************************************************************
// *** LCD用拡大オブジェクトクラス ***
//**********************************************************************************
class CLcdScaleUp : public CObject2DLcd
{
public:
	CLcdScaleUp(const int nPriority = CObject2DLcd::GetDefaultPriority());
	~CLcdScaleUp();

	static CLcdScaleUp *Create(const Vector3 &pos, const Vector2 &targetSize, const int nFrame);

	HRESULT Init(const Vector3 &pos, const Vector2 &targetSize, const int nFrame);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	bool IsFinish(void) const { return m_nCounter >= m_nFrame; }

private:
	Vector2 m_targetSize = VECTOR2_NULL;	// 最終的なサイズ
	int m_nFrame = 0;		// 拡大にかけるフレーム数
	int m_nCounter = 0;		// 経過フレーム数
};
#endif
