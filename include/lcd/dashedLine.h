//==================================================================================
// 
// LCD用点線クラスのヘッダーファイル [dashedLine.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _DASHED_LINE_H_		// インクルードガード
#define _DASHED_LINE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/2d/object2DLcd.h"

//**********************************************************************************
// *** LCD用点線クラス ***
//**********************************************************************************
class CDashedLine : public CObject2DLcd
{
public:
	CDashedLine(const int nPriority = CObject2DLcd::GetDefaultPriority());
	~CDashedLine();

	static CDashedLine *Create(const Vector3 &start, const Vector3 &end, const Vector2 &oneLineSize);

	HRESULT Init(const Vector3 &start, const Vector3 &end, const Vector2 &oneLineSize);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	void SetStart(const Vector3 &start);
	void SetEnd(const Vector3 &end);

private:
	Vector3 m_start = VECTOR3_NULL;		// 始点
	Vector3 m_end = VECTOR3_NULL;		// 終点
	Vector2 m_oneLineSize = VECTOR2_NULL;		// 一つ当たりのサイズ
};
#endif
