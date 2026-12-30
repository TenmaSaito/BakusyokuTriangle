//==================================================================================
// 
// レンダラークラスのヘッダーファイル [renderer.h]
// Author : TENMA SAITO
// Date   : 2026/5/8
// 
//==================================================================================
#ifndef _RENDERER_H_		// インクルードガード
#define _RENDERER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define ENABLE_MULTI_TARGET_RENDERING		// マルチターゲットレンダリング
#define ENABLE_FEEDBACK_EFFECT				// フィードバックエフェクト

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CCamera;
class CMRTManager;

namespace ManagerContext
{
	struct RenderContext;
}

//**********************************************************************************
// *** レンダラークラス ***
//**********************************************************************************
class CRenderer
{
public:
	CRenderer();
	~CRenderer();

	HRESULT Init(const HWND hWnd, const BOOL bWindow);
	void Uninit(void);
	void Update(const ManagerContext::RenderContext &context);
	void Draw(const ManagerContext::RenderContext &context);
	LPDIRECT3D9 GetD3DObject(void) const;
	LPDIRECT3DDEVICE9 GetDevice(void) const;
	void SetDefaultTarget(void);
	void ChangeTarget(const Vector3 &posV, 
		const Vector3 &posR, 
		const Vector3 &vecU,
		const D3DVIEWPORT9 *pViewport = nullptr);
	void ChangeTarget(const CCamera *pFocus);
	LPDIRECT3DTEXTURE9 GetTextureMT(void) { return m_apTextureMT[0]; }
	LPDIRECT3DTEXTURE9 GetTargetTexture(const int nIdxTarget) const;
	void SetEnableFeedBack(const bool bEnable) { m_bEnableFeedBack = bEnable; }
	bool GetEnableFeedBack(void) const { return m_bEnableFeedBack; }
	void SetEnableWireFrame(const bool bEnable);
	bool GetEnableWireFrame(void) const { return m_bEnableWireFrame; }

private:
	static constexpr int FEEDBACK_TEX_NUM = 2;			// フィードバックエフェクト用バッファの配列数

	void DrawFeedBack(void);
	void DrawScreen(void);
	void SwapTarget(void);

	LPDIRECT3D9 m_pD3D = nullptr;					// Direct3Dオブジェクトへのポインタ
	LPDIRECT3DDEVICE9 m_pD3DDevice = nullptr;		// 〃デバイスへのポインタ
	std::unique_ptr<CMRTManager> m_pMRTManager;		// マルチレンダリングターゲットマネージャー
	LPDIRECT3DSURFACE9 m_pRenderDef = nullptr;	// デフォルトインターフェース
	LPDIRECT3DSURFACE9 m_pZBuffDef = nullptr;		// 〃Zバッファ
	D3DVIEWPORT9 m_viewportDef = {};			// 〃ビューポート
	Matrix m_mtxProjDef;			// 〃プロジェクションマトリックス
	Matrix m_mtxViewDef;			// 〃ビューマトリックス
#ifdef ENABLE_FEEDBACK_EFFECT
	LPDIRECT3DTEXTURE9 m_apTextureMT[FEEDBACK_TEX_NUM] = {};		// レンダリングターゲット用テクスチャ
	LPDIRECT3DSURFACE9 m_apRenderMT[FEEDBACK_TEX_NUM] = {};		// テクスチャレンダリング用インターフェース
	LPDIRECT3DVERTEXBUFFER9 m_pVtxBuffMT = nullptr;	// フィードバックエフェクト用頂点バッファ
	bool m_bEnableFeedBack = false;					// フィードバックエフェクトの有無
#else
	LPDIRECT3DTEXTURE9 m_pTextureMT = nullptr;	// レンダリングターゲット用テクスチャ
	LPDIRECT3DSURFACE9 m_pRenderMT = nullptr;		// テクスチャレンダリング用インターフェース
#endif
	LPDIRECT3DSURFACE9 m_pZBuffMT = nullptr;		// 〃Zバッファ
	D3DVIEWPORT9 m_viewportMT = {};			// 〃ビューポート
	bool m_bEnableWireFrame = false;		// ワイヤーフレームのフラグ
};
#endif