//==================================================================================
// 
// カメラクラスのヘッダーファイル [camera.h]
// Author : TENMA SAITO
// Date   : 2026/5/8
// 
//==================================================================================
#ifndef _CAMERA_H_		// インクルードガード
#define _CAMERA_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"

//**********************************************************************************
// *** カメラクラス ***
// INFO : 所有とフォーカスは各シーンの CCameraHolder が管理する
//**********************************************************************************
class CCamera
{
public:
	CCamera();
	virtual ~CCamera();

	static std::unique_ptr<CCamera> Create(const Vector3 &posV, const Vector3 &posR);

	virtual void Uninit(void);
	virtual void Update(void);
	void Begin(void);
	void End(void);
	bool IsVisible(const Vector3 &pos);
	void SetPosV(const Vector3 &posV) { m_posV = posV; }
	const Vector3 *GetPosV(void) const { return &m_posV; }
	void SetPosR(const Vector3 &posR) { m_posR = posR; }
	const Vector3 *GetPosR(void) const { return &m_posR; }
	void SetVecU(const Vector3 &vecU) { m_vecU = vecU; }
	const Vector3 *GetVecU(void) const { return &m_vecU; }
	void SetRotate(const Vector3 &rotate) { m_rot = rotate; }
	const Vector3 *GetRotate(void) const { return &m_rot; }
	void SetFovy(const float fFovy) { m_fFovy = fFovy; }
	float GetFovy(void) const {	return m_fFovy; }
	void SetNear(const float fNear) { m_fNear = fNear; }
	float GetNear(void) const { return m_fNear; }
	void SetFar(const float fFar) { m_fFar = fFar; }
	float GetFar(void) const { return m_fFar; }
	Vector3 GetRay(void) const;
	Vector3 GetRayToScreen(const Vector3 &screenPos);
	void SetViewport(const D3DVIEWPORT9 &vp) { m_vp = vp; }
	const D3DVIEWPORT9 *GetViewport(void) const { return &m_vp; }
	void SetPixelFog(Color col, float fStart, float fEnd);
	void SetEnablePixelFog(const bool bEnable) { m_bEnableFog = bEnable; }

protected:
	virtual void Init(const Vector3 &posV, const Vector3 &posR);
	virtual void SetCamera(void);

private:
	static constexpr D3DVIEWPORT9 DEFAULT_VP = D3DVIEWPORT9{ 0,0,SCREEN_WIDTH, SCREEN_HEIGHT, 0.0f, 1.0f };		// デフォルトのビューポート

	D3DVIEWPORT9 m_vpDef = DEFAULT_VP;		// 設置前のビューポート (End で戻す)
	Matrix m_mtxProjection;		// プロジェクションマトリックス
	Matrix m_mtxView;			// ビューマトリックス
	Vector3 m_posV = VECTOR3_NULL;			// 視点	
	Vector3 m_posR = VECTOR3_NULL;			// 注視点
	Vector3 m_vecU = VECTOR3_NULL;			// 上方向ベクトル
	Vector3 m_rot = VECTOR3_NULL;			// 向き
	D3DVIEWPORT9 m_vp = {};					// ビューポート設定
	Color m_colFog = COLOR_NULL;			// ピクセルフォグの色
	float m_fStart = 0.0f, m_fEnd = 0.0f;	// フォグの開始・終了位置
	float m_fFovy = 0.0f;					// 視野角
	float m_fNear = 0.0f, m_fFar = 0.0f;	// カメラの描画最小・最長距離
	bool m_bEnableOrtho = false;	// 正射影投影の有効化
	bool m_bEnableFog = false;		// フォグの有効化
};
#endif