//==================================================================================
// 
// LCD用エフェクトクラスのヘッダーファイル [lcdScreenEffect.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _LCD_SCREEN_EFFECT_H_
#define _LCD_SCREEN_EFFECT_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/2d/object2D.h"

//**********************************************************************************
// *** LCD用エフェクトクラス ***
//**********************************************************************************
class CLcdScreenEffect : public CObject2D
{
public:
	CLcdScreenEffect(const int nPriority = DEFAULT_EFFECT_PRIORITY);
	~CLcdScreenEffect();

	static CLcdScreenEffect *Create(const Vector3 &pos,
		const Vector2 &size, 
		const int nLife,
		const float fSpeed);

	HRESULT Init(const Vector3 &pos, 
		const Vector2 &size, 
		const int nLife,
		const float fSpeed);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	static constexpr int GetDefaultPriority(void) { return DEFAULT_EFFECT_PRIORITY; }	// 既定の優先順位を取得

private:
	Vector2 m_sizeDef = VECTOR2_NULL;		// 出現時のサイズ
	int m_nLife = 0;				// 体力
	int m_nCounterFrame = 0;		// フレームカウント
	float m_fSpeed = 0.0f;			// 拡大速度
	float m_fCosFrame = 0.0f;		// コサインに渡す値
};
#endif