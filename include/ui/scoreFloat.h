//==================================================================================
// 
// LCDから浮かび上がるスコア表示クラスのヘッダーファイル [scoreFloat.h]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
#ifndef _SCOREFLOAT_H_		// インクルードガード
#define _SCOREFLOAT_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/base/object.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CScore;
class CStage;
class CStageNumber3DByLcd;

//**********************************************************************************
// *** LCDから浮かび上がるスコア表示クラス ***
//**********************************************************************************
class CScoreFloat : public CObject
{
public:
	CScoreFloat(const int nPriority = SCOREFLOAT_PRIORITY);
	~CScoreFloat() override;

	static CScoreFloat *Create(CScore *pScore, CStage *pStage);

	HRESULT Init(CScore *pScore, CStage *pStage);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	void Despawn(void);
	bool IsDespawn(void) const { return m_bDespawn; }
	static constexpr int GetDefaultPriority(void) { return SCOREFLOAT_PRIORITY; }

private:
	static constexpr int SCOREFLOAT_PRIORITY = DEFAULT_3DUI_PRIORITY;		// 基本優先順位

	float CalcHeight(void) const;
	float CalcDespawnHeight(void) const;
	void CreateParticle(void) const;

	CScore *m_pScore = nullptr;		// 表示元のスコア (LCD側は影として残す)
	std::vector<std::unique_ptr<CStageNumber3DByLcd>> m_vpNumber3D;		// 浮かび上がる数値オブジェクト
	float m_fDespawnHeight = 0.0f;	// 消滅開始時の高さ
	float m_fSinkHeight = 0.0f;		// 沈みきる高さ (LCDの面より下)
	int m_nCounterDespawn = 0;		// 消滅演出用カウント
	bool m_bDespawn = false;		// デスポーンフラグ
};
#endif
