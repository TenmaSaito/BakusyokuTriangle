//==================================================================================
// 
// スクリーンエフェクトクラスのヘッダーファイル [screenEffect.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _SCREEN_EFFECT_H_		// インクルードガード
#define _SCREEN_EFFECT_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/2d/object2D.h"

//**********************************************************************************
// *** スクリーンエフェクトクラス ***
//**********************************************************************************
class CScreenEffect : public CObject2D
{
public:
	CScreenEffect(const int nPriority = SCREEN_EFFECT_PRIORITY);
	~CScreenEffect();

	static CScreenEffect *Create(const Color &color,
		const float fFlashFrame);

	HRESULT Init(const Color &color,
		const float fFlashFrame);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	static constexpr int GetDefaultPriority(void) { return SCREEN_EFFECT_PRIORITY; }	// 既定の優先順位を取得
	void Flash(const float fAlpha = DEFAULT_FLASH_ALPHA);

	static CScreenEffect *Find(void);	// シーン上のインスタンスを検索

private:
	static constexpr int SCREEN_EFFECT_PRIORITY = TOP_2DUI_PRIORITY;		// スクリーンエフェクトの描画順位

	static constexpr float DEFAULT_FLASH_ALPHA = 1.0f;		// デフォルトのフラッシュ光度
	float m_fAlphaDecrease = 0.0f;
};
#endif