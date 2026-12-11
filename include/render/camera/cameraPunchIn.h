//==================================================================================
// 
// カメラのパンチイン管理クラスのヘッダーファイル [cameraPunchIn.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _CAMERA_PUNCH_IN_H_
#define _CAMERA_PUNCH_IN_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/base/object.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CCamera;

//**********************************************************************************
// *** カメラのパンチイン管理クラス ***
//**********************************************************************************
class CCameraPunchIn : public CObject
{
public:
	CCameraPunchIn();
	~CCameraPunchIn();

	static CCameraPunchIn *Create(CCamera *pCamera, const Vector3 &punchPosV, const int nFrame);
	static CCameraPunchIn *Create(CCamera *pCamera, const float fLengthZoom, const int nFrame);

	HRESULT Init(CCamera *pCamera, const Vector3 &punchPosV, const int nFrame);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	static constexpr int GetDefaultPriority(void) { return CAMERA_PUNCH_PRIORITY; }	// 既定の優先順位を取得

private:
	static constexpr int CAMERA_PUNCH_PRIORITY = FIRST_PRIORITY;		// パンチイン管理の優先順位
	CCamera *m_pCamera = nullptr;	// カメラへのポインタ
	Vector3 m_posV = VECTOR3_NULL;	// カメラの初期位置
	Vector3 m_punchPosV = VECTOR3_NULL;	// カメラの設定位置
	int m_nCounterFrame = 0;		// フレームカウント
	int m_nLife = 0;				// 寿命
	float m_fFrameValue = 0.0f;		// 一フレーム当たりの補間増加量
};
#endif
