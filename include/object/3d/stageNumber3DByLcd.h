//==================================================================================
// 
// ステージ上のLCDから浮かび上がる3D数値クラスのヘッダーファイル [stageNumber3DByLcd.h]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
#ifndef _STAGE_NUMBER3D_BY_LCD_H_		// インクルードガード
#define _STAGE_NUMBER3D_BY_LCD_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/3d/number3D.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CStage;

//**********************************************************************************
// *** ステージ上のLCDから浮かび上がる3D数値クラス ***
//**********************************************************************************
class CStageNumber3DByLcd : public CNumber3D
{
public:
	// LCDの情報
	struct LCD
	{
		Vector3 pos = VECTOR3_NULL;		// LCD上の位置
		Vector2 size = VECTOR2_NULL;	// LCD上でのサイズ
		Vector2 lcdSize = VECTOR2_NULL;	// LCDのサイズ
	};

	CStageNumber3DByLcd();
	~CStageNumber3DByLcd() override;

	static CStageNumber3DByLcd *Create(const LCD &lcd,
		const float fHeight,
		const Vector3 &rot,
		CStage *pStage,
		const int nValue);

	HRESULT Init(const LCD &lcd,
		const float fHeight,
		const Vector3 &rot,
		CStage *pStage,
		const int nValue);
	void Uninit(void) override;
	void Update(void) override;
	void Draw(void) override;

private:
};
#endif
