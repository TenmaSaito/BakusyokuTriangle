//==================================================================================
// 
// LCDから浮かび上がるタイマー表示クラスのヘッダーファイル [timerFloat.h]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
#ifndef _TIMERFLOAT_H_		// インクルードガード
#define _TIMERFLOAT_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/base/object.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CTimer;
class CStage;
class CStageNumber3DByLcd;

//**********************************************************************************
// *** LCDから浮かび上がるタイマー表示クラス ***
//**********************************************************************************
class CTimerFloat : public CObject
{
public:
	CTimerFloat(const int nPriority = TIMERFLOAT_PRIORITY);
	~CTimerFloat() override;

	static CTimerFloat *Create(CTimer *pTimer, CStage *pStage);

	HRESULT Init(CTimer *pTimer, CStage *pStage);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	void Despawn(void);
	bool IsDespawn(void) const { return m_bDespawn; }
	static constexpr int GetDefaultPriority(void) { return TIMERFLOAT_PRIORITY; }	// 既定の優先順位を取得

private:
	static constexpr int TIMERFLOAT_PRIORITY = DEFAULT_3DUI_PRIORITY;		// 基本優先順位

	float CalcHeight(void) const;
	float CalcDespawnHeight(void) const;
	void CreateParticle(void) const;

	CTimer *m_pTimer = nullptr;		// 表示元のタイマー (LCD側は影として残す)
	std::vector<std::unique_ptr<CStageNumber3DByLcd>> m_vpNumber3D;		// 浮かび上がる数値オブジェクト
	float m_fDespawnHeight = 0.0f;	// 消滅開始時の高さ
	float m_fSinkHeight = 0.0f;		// 沈みきる高さ (LCDの面より下)
	int m_nCounterDespawn = 0;		// 消滅演出用カウント
	bool m_bDespawn = false;		// デスポーンフラグ
};
#endif
