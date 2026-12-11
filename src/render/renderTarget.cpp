//==================================================================================
// 
// レンダーターゲットクラスのソースファイル [renderTarget.cpp]
// Author : TENMA SAITO
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "render/renderTarget.h"
#include "render/camera/camera.h"

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CRenderTarget::Init(const Desc &desc, const LPDIRECT3DDEVICE9 pDevice)
{
	// Zバッファ作成
	if (FAILED(pDevice->CreateDepthStencilSurface(desc.uWidth,
		desc.uHeight,
		desc.dsFormat,
		D3DMULTISAMPLE_NONE,
		0,
		TRUE,
		&m_pZBuff,
		NULL)))
	{ // Zバッファ生成失敗
		return E_FAIL;
	}

	// クリアフラグを立てる
	m_dwClearFlag = D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER;
	if (desc.dsFormat == D3DFMT_D24S8 || desc.dsFormat == D3DFMT_D24FS8) m_dwClearFlag |= D3DCLEAR_STENCIL;

	LPDIRECT3DSURFACE9 pRenderDef = nullptr;	// 今のレンダーターゲット
	LPDIRECT3DSURFACE9 pZBuffDef = nullptr;		// 今のZバッファ

	for (int nCntMulti = 0; nCntMulti < (desc.bDoubleBuffer ? 2 : 1); nCntMulti++)
	{
		// レンダリングターゲット用テクスチャ作成
		if (FAILED(pDevice->CreateTexture(desc.uWidth,
			desc.uHeight,
			1,
			D3DUSAGE_RENDERTARGET,
			desc.texFormat,
			D3DPOOL_DEFAULT,
			&m_apTarget[nCntMulti],
			NULL)))
		{ // テクスチャ作成失敗
			return E_FAIL;
		}

		// テクスチャレンダリング用インターフェース取得
		if (FAILED(m_apTarget[nCntMulti]->GetSurfaceLevel(0, &m_apSurface[nCntMulti])))
		{ // インターフェース取得失敗
			return E_FAIL;
		}

		// 現在のレンダリングターゲットとZバッファを取得
		if (FAILED(pDevice->GetRenderTarget(0, &pRenderDef))
			|| FAILED(pDevice->GetDepthStencilSurface(&pZBuffDef)))
		{ // 取得失敗
			return E_FAIL;
		}

		// レンダリングターゲットを切り替え
		if (FAILED(pDevice->SetRenderTarget(0, m_apSurface[nCntMulti]))
			|| FAILED(pDevice->SetDepthStencilSurface(m_pZBuff)))
		{ // 切り替え失敗
			return E_FAIL;
		}

		// レンダリングターゲットをクリア
		if (FAILED(pDevice->Clear(0, NULL,
			m_dwClearFlag,
			desc.dwClearCol, 1.0f, 0)))
		{ // クリア失敗
			return E_FAIL;
		}

		// レンダリングターゲットを元に戻す
		if (FAILED(pDevice->SetRenderTarget(0, pRenderDef))
			|| FAILED(pDevice->SetDepthStencilSurface(pZBuffDef)))
		{ // 切り替え失敗
			return E_FAIL;
		}

		// 参照カウントを減らす
		SafeRelease(pRenderDef);
		SafeRelease(pZBuffDef);
	}

	// ビューポートを作成
	m_vp.Width = desc.uWidth;
	m_vp.Height = desc.uHeight;
	m_vp.MinZ = 0.0f;
	m_vp.MaxZ = 1.0f;
	m_vp.X = 0;
	m_vp.Y = 0;

	// 変数を保存
	m_desc = desc;

	// 成功
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CRenderTarget::Uninit(void)
{ // バッファ解放
	for (int nCntBuff = 0; nCntBuff < 2; nCntBuff++)
	{
		SafeRelease(m_apTarget[nCntBuff]);
		SafeRelease(m_apSurface[nCntBuff]);
	}

	SafeRelease(m_pZBuff);
}

//==================================================================================
// --- レンダーターゲット設定処理 (全設定) ---
//==================================================================================
HRESULT CRenderTarget::SetTarget(const LPDIRECT3DDEVICE9 pDevice,
	const float fFovy,
	const float fNear,
	const float fFar,
	const Vector3 *pPosV,
	const Vector3 *pPosR,
	const Vector3 *pVecU)
{ // レンダリングターゲットを切り替え
	if (FAILED(ChangeRenderTarget(pDevice))) return E_FAIL;

	Matrix mtxProj, mtxView;	// ビュー・プロジェクションマトリックス
	float fAspect;				// アスペクト比

	// ビューポート設定
	pDevice->SetViewport(&m_vp);

	// マトリックスの初期化
	D3DXMatrixIdentity(&mtxProj);
	D3DXMatrixIdentity(&mtxView);

	// プロジェクションマトリックスの作成
	fAspect = static_cast<float>(m_vp.Width) / static_cast<float>(m_vp.Height);
	D3DXMatrixPerspectiveFovLH(&mtxProj,
		D3DXToRadian(fFovy),
		fAspect,
		fNear,
		fFar);

	// プロジェクションマトリックスの設定
	pDevice->SetTransform(D3DTS_PROJECTION, &mtxProj);

	// ビューマトリックスの作成
	D3DXMatrixLookAtLH(&mtxView,
		pPosV,
		pPosR,
		pVecU);

	// ビューマトリックスの設定
	pDevice->SetTransform(D3DTS_VIEW, &mtxView);

	// 成功
	return S_OK;
}

//==================================================================================
// --- レンダーターゲット設定処理 (カメラの設定を利用) ---
//==================================================================================
HRESULT CRenderTarget::Begin(const LPDIRECT3DDEVICE9 pDevice, CCamera *pCam)
{ // null参照防止
	if (pCam == nullptr) return E_FAIL;

	// ビューポートが合っていない場合アサート
	D3DVIEWPORT9 vp = *pCam->GetViewport();
	assert(m_vp.Width >= vp.Width + vp.X 
		&& m_vp.Height >= vp.Height + vp.Y);
	
	// レンダリングターゲットに描画するための準備
	if (FAILED(ChangeRenderTarget(pDevice))) return E_FAIL;		// レンダリングターゲットを切り替え
	Clear(pDevice);		// ターゲットをクリア

	// 紐づけられたカメラで描画開始
	pCam->Begin();

	// 成功
	return S_OK;
}

//==================================================================================
// --- レンダーターゲット設定終了処理 (カメラの設定を利用) ---
//==================================================================================
void CRenderTarget::End(CCamera *pCam)
{ // カメラが無いならスキップ
	if (pCam == nullptr) return;
	pCam->End();		// カメラを終了
}

//==================================================================================
// --- レンダーターゲット入れ替え処理 ---
//==================================================================================
void CRenderTarget::Swap(void)
{ // ダブルバッファリングが有効な場合のみ実行
	if (m_desc.bDoubleBuffer == false) return;

	std::swap(m_apTarget[0], m_apTarget[1]);
	std::swap(m_apSurface[0], m_apSurface[1]);
}

//==================================================================================
// --- レンダーターゲット切り替え処理 ---
//==================================================================================
HRESULT CRenderTarget::ChangeRenderTarget(const LPDIRECT3DDEVICE9 pDevice)
{ // レンダリングターゲットを切り替え
	const HRESULT hrTarget = pDevice->SetRenderTarget(0, m_apSurface[0]);
	const HRESULT hrDepth = pDevice->SetDepthStencilSurface(m_pZBuff);
	if (FAILED(hrTarget) || FAILED(hrDepth)) return E_FAIL;

	// 成功
	return S_OK;
}

//==================================================================================
// --- レンダーターゲットのクリア処理 ---
//==================================================================================
void CRenderTarget::Clear(const LPDIRECT3DDEVICE9 pDevice)
{
	pDevice->Clear(0, NULL, m_dwClearFlag, m_desc.dwClearCol, 1.0f, 0);
}
