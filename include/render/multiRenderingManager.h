//==================================================================================
// 
// マルチレンダーターゲット管理クラスのヘッダーファイル [multiRenderingManager.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _MULTI_RENDERING_MANAGER_H_		// インクルードガード
#define _MULTI_RENDERING_MANAGER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "render/renderTarget.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CCamera;

//**********************************************************************************
// *** MRT管理クラス ***
//**********************************************************************************
class CMRTManager
{
public:
	// レンダーターゲットの種類
	enum class TARGET {
		SCENE,	// シーン (デフォルト)
		LCD,	// スマホ画面
		MAX,
		NONE = -1
	};

	CMRTManager() = default;
	~CMRTManager() = default;

	void Register(std::unique_ptr<CRenderTarget> pRender, TARGET type);
	void UnRegisterAll(void);
	HRESULT Begin(const TARGET type, const LPDIRECT3DDEVICE9 pDevice, CCamera *pCamera);
	HRESULT End(const LPDIRECT3DDEVICE9 pDevice, CCamera *pCamera);
	LPDIRECT3DTEXTURE9 GetFrontTexture(const TARGET type);
	LPDIRECT3DTEXTURE9 GetBackTexture(const TARGET type);

private:
	static constexpr int NUM_TARGET = static_cast<int>(TARGET::MAX);		// レンダーターゲットの総数
	std::array<std::unique_ptr<CRenderTarget>, NUM_TARGET> m_apRenderTarget = {};		// レンダーターゲットの配列
	LPDIRECT3DSURFACE9 m_pRenderDef = nullptr;	// デフォルトインターフェース
	LPDIRECT3DSURFACE9 m_pZBuffDef = nullptr;	// デフォルトZバッファ
	D3DVIEWPORT9 m_vpDef = {};				// デフォルトビューポート
	TARGET m_currentType = TARGET::NONE;	// 現在のターゲット
};
#endif