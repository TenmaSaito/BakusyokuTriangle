//==================================================================================
// 
// レンダーターゲットクラスのヘッダーファイル [renderTarget.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _RENDER_TARGET_H_		// インクルードガード
#define _RENDER_TARGET_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CCamera;

//**********************************************************************************
// *** レンダーターゲットクラス ***
//**********************************************************************************
class CRenderTarget
{
public:
	// 生成時に渡す情報
	struct Desc
	{
		UINT uWidth = 0;	// 幅
		UINT uHeight = 0;	// 高さ
		D3DFORMAT dsFormat = D3DFMT_D24S8;		// 深度・ステンシルフォーマット
		D3DFORMAT texFormat = D3DFMT_A8R8G8B8;	// テクスチャフォーマット
		D3DCOLOR dwClearCol = 0x00000000;		// 画面クリア色
		bool bDoubleBuffer = false;				// フィードバックフラグ
	};

	CRenderTarget() = default;
	~CRenderTarget() { Uninit(); }

	HRESULT Init(const Desc &desc, const LPDIRECT3DDEVICE9 pDevice);
	void Uninit(void);
	HRESULT SetTarget(const LPDIRECT3DDEVICE9 pDevice,
		const float fFovy,
		const float fNear,
		const float fFar,
		const Vector3 *pPosV,
		const Vector3 *pPosR,
		const Vector3 *pVecU);
	HRESULT Begin(const LPDIRECT3DDEVICE9 pDevice);
	void End(void);
	void BindCamera(CCamera *pCamera) { m_pCamera = pCamera; }
	LPDIRECT3DTEXTURE9 GetFrontTexture(void) const { return m_apTarget[0]; }
	LPDIRECT3DTEXTURE9 GetBackTexture(void) const { return (m_desc.bDoubleBuffer) ? m_apTarget[1] : nullptr; }
	void Swap(void);

private:
	HRESULT ChangeRenderTarget(const LPDIRECT3DDEVICE9 pDevice);
	void Clear(const LPDIRECT3DDEVICE9 pDevice);

	LPDIRECT3DTEXTURE9 m_apTarget[2] = {};  // レンダーターゲット
	LPDIRECT3DSURFACE9 m_apSurface[2] = {}; // テクスチャレンダリング用インターフェース
	LPDIRECT3DSURFACE9 m_pZBuff = nullptr;   // Zバッファ
	D3DVIEWPORT9 m_vp = {};				// ビューポート
	CCamera *m_pCamera = nullptr;		// カメラへのポインタ
	Desc m_desc = {};			// 設定
	DWORD m_dwClearFlag = 0;	// D3DCLEARフラグ
};
#endif
