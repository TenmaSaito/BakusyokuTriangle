//==================================================================================
// 
// ステージ上のLCDから浮かび上がる3Dポリゴンクラスのヘッダーファイル [stagePolygon3DByLcd.h]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
#ifndef _STAGE_POLYGON3D_BY_LCD_H_		// インクルードガード
#define _STAGE_POLYGON3D_BY_LCD_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/3d/object3D.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CStage;
class CObject2DLcd;

//**********************************************************************************
// *** ステージ上のLCDから浮かび上がる3Dポリゴンクラス ***
//**********************************************************************************
class CStagePolygon3DByLcd : public CObject3D
{
public:
	// LCDの情報
	struct LCD
	{
		Vector3 pos = VECTOR3_NULL;		// LCD上の位置
		Vector2 size = VECTOR2_NULL;	// LCD上でのサイズ
		Vector2 lcdSize = VECTOR2_NULL;	// LCDのサイズ
	};

	CStagePolygon3DByLcd(const int nPriority = DEFAULT_OBJ3D_PRIORITY);
	~CStagePolygon3DByLcd();

	static CStagePolygon3DByLcd *Create(const LCD &lcd,
		const float fHeight,
		const Vector3 &rot,
		CStage *pStage);

	HRESULT Init(const LCD &lcd,
		const float fHeight,
		const Vector3 &rot,
		CStage *pStage);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	void Despawn(void);
	bool IsDespawn(void) const { return m_bDespawn; }
	void SetShadow(CObject2DLcd *pShadow) { m_pShadow = pShadow; }
	static constexpr int GetDefaultPriority(void) { return DEFAULT_OBJ3D_PRIORITY; }	// 既定の優先順位を取得

private:
	void UpdateDespawn(void);
	float CalcHeight(void) const;
	void CreateParticle(CStage *pStage) const;

	CObject2DLcd *m_pShadow = nullptr;	// LCD側の影 (終了時に一緒に破棄する)
	float m_fHeight = 0.0f;			// 浮かせる高さ
	float m_fDespawnHeight = 0.0f;	// 消滅開始時の高さ
	float m_fSinkHeight = 0.0f;		// 沈みきる高さ (LCDの面より下)
	int m_nCounterDespawn = 0;		// 消滅演出用カウント
	bool m_bDespawn = false;		// デスポーンフラグ
};
#endif
