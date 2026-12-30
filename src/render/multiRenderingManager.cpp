//==================================================================================
// 
// マルチレンダーターゲット管理クラスのソースファイル [multiRenderingManager.cpp]
// Author : TENMA SAITO
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "render/multiRenderingManager.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#ifdef _DEBUG
#define ENABLE_ASSERT
#undef ENABLE_ASSERT
#endif

//==================================================================================
// --- レンダーターゲット登録処理 ---
//==================================================================================
void CMRTManager::Register(std::unique_ptr<CRenderTarget> pRender, TARGET type)
{
	UINT uIdx = static_cast<UINT>(type);				// インデックス

#ifdef ENABLE_ASSERT
	// 配列外アクセス防止
	assert(uIdx < NUM_TARGET);
#endif 
	if (uIdx >= NUM_TARGET) return;

	decltype(auto) pTarget = m_apRenderTarget[uIdx];	// レンダーターゲット
	if (pTarget != nullptr)
	{ // 既に存在する場合解放する
		pTarget->Uninit();
		pTarget.reset();
	}

	pTarget = std::move(pRender);		// レンダーターゲット保存
}

//==================================================================================
// --- レンダーターゲットの破棄処理 ---
//==================================================================================
void CMRTManager::UnRegisterAll(void)
{
	for (int nCntRenderTarget = 0; nCntRenderTarget < NUM_TARGET; nCntRenderTarget++)
	{ // レンダーターゲットを破棄
		decltype(auto) pTarget = m_apRenderTarget[nCntRenderTarget];	// レンダーターゲット
		SafeUniqueUninit(pTarget);
	}
}

//==================================================================================
// --- レンダーターゲットの設定処理 ---
//==================================================================================
HRESULT CMRTManager::Begin(const TARGET type, const LPDIRECT3DDEVICE9 pDevice, CCamera *pCamera)
{ // レンダーターゲットクラスを確認
	UINT uIdx = static_cast<UINT>(type);				// インデックス

#ifdef ENABLE_ASSERT
	// 配列外アクセス防止
	assert(uIdx < NUM_TARGET);
#endif
	if (uIdx >= NUM_TARGET) return E_INVALIDARG;

	decltype(auto) pTarget = m_apRenderTarget[uIdx];	// レンダーターゲット

#ifdef ENABLE_ASSERT
	// nullアクセス防止
	assert(pTarget != nullptr && pCamera != nullptr);
#endif
	if (pTarget == nullptr || pCamera == nullptr) return E_POINTER;

	// 現在のレンダリングターゲットとZバッファを取得
	if (FAILED(pDevice->GetRenderTarget(0, &m_pRenderDef))
		|| FAILED(pDevice->GetDepthStencilSurface(&m_pZBuffDef))
		|| FAILED(pDevice->GetViewport(&m_vpDef)))
	{ // 取得失敗
		return E_FAIL;
	}

	// レンダーターゲット変更
	m_currentType = type;
	pTarget->Swap();
	if (FAILED(pTarget->Begin(pDevice, pCamera)))
	{ // レンダリングターゲットやZバッファ、ビューポートを戻す
		if (FAILED(pDevice->SetRenderTarget(0, m_pRenderDef))
			|| FAILED(pDevice->SetDepthStencilSurface(m_pZBuffDef))
			|| FAILED(pDevice->SetViewport(&m_vpDef)))
		{ // 取得失敗
			// 参照カウントを減らす
			SafeRelease(m_pRenderDef);
			SafeRelease(m_pZBuffDef);
			return E_FAIL;
		}

		// 参照カウントを減らす
		SafeRelease(m_pRenderDef);
		SafeRelease(m_pZBuffDef);
		return E_FAIL;
	}

	// 成功
	return S_OK;
}

//==================================================================================
// --- レンダーターゲットの終了処理 ---
//==================================================================================
HRESULT CMRTManager::End(const LPDIRECT3DDEVICE9 pDevice, CCamera *pCamera)
{ // レンダーターゲットクラスを確認
	UINT uIdx = static_cast<UINT>(m_currentType);		// インデックス

#ifdef ENABLE_ASSERT
	// 配列外アクセス防止
	assert(uIdx < NUM_TARGET);
#endif
	if (uIdx >= NUM_TARGET) return E_INVALIDARG;
	decltype(auto) pTarget = m_apRenderTarget[uIdx];	// レンダーターゲット

#ifdef ENABLE_ASSERT
	// nullアクセス防止
	assert(pTarget != nullptr && pCamera != nullptr);
#endif
	if (pTarget == nullptr || pCamera == nullptr) return E_POINTER;

	// ターゲットの終了
	pTarget->End(pCamera);

	// レンダリングターゲットやZバッファ、ビューポートを戻す
	if (FAILED(pDevice->SetRenderTarget(0, m_pRenderDef))
		|| FAILED(pDevice->SetDepthStencilSurface(m_pZBuffDef))
		|| FAILED(pDevice->SetViewport(&m_vpDef)))
	{ // 取得失敗
		// 参照カウントを減らす
		SafeRelease(m_pRenderDef);
		SafeRelease(m_pZBuffDef);
		return E_FAIL;
	}

	// 参照カウントを減らす
	SafeRelease(m_pRenderDef);
	SafeRelease(m_pZBuffDef);

	// 成功
	return S_OK;
}

//==================================================================================
// --- 前面テクスチャの取得処理 ---
//==================================================================================
LPDIRECT3DTEXTURE9 CMRTManager::GetFrontTexture(const TARGET type)
{
	UINT uIdx = static_cast<UINT>(type);		// インデックス

#ifdef ENABLE_ASSERT
	// 配列外アクセス防止
	assert(uIdx < NUM_TARGET);
#endif
	if (uIdx >= NUM_TARGET) return nullptr;

	decltype(auto) pTarget = m_apRenderTarget[uIdx];	// レンダーターゲット

#ifdef ENABLE_ASSERT
	// nullアクセス防止
	assert(pTarget != nullptr);
#endif
	if (pTarget == nullptr) return nullptr;

	return pTarget->GetFrontTexture();
}

//==================================================================================
// --- 背面テクスチャの取得処理 ---
//==================================================================================
LPDIRECT3DTEXTURE9 CMRTManager::GetBackTexture(const TARGET type)
{
	UINT uIdx = static_cast<UINT>(type);		// インデックス

#ifdef ENABLE_ASSERT
	// 配列外アクセス防止
	assert(uIdx < NUM_TARGET);
#endif
	if (uIdx >= NUM_TARGET) return nullptr;

	decltype(auto) pTarget = m_apRenderTarget[uIdx];	// レンダーターゲット

#ifdef ENABLE_ASSERT
	// nullアクセス防止
	assert(pTarget != nullptr);
#endif
	if (pTarget == nullptr) return nullptr;

	return pTarget->GetBackTexture();
}