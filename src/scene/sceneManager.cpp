//==================================================================================
//
// シーンマネージャクラスのソースファイル [sceneManager.cpp]
// Author : TENMA SAITO
// Date   : 2026/11/22
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "scene/sceneManager.h"
#include "core/serviceLocator.h"
#include "render/renderer.h"
#include "object/base/object.h"
#include "input/inputSystem.h"

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CSceneManager::CSceneManager()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CSceneManager::~CSceneManager()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CSceneManager::Init(CRenderer *pRenderer,
	CLight *pLight,
	CSound *pSound,
	CSceneTransition *pTransition,
	const int nTransitionFrame)
{
	m_pRenderer = pRenderer;
	m_pLight = pLight;
	m_pSound = pSound;
	m_pTransition = pTransition;
	m_nTransitionFrame = nTransitionFrame;

	return (m_pRenderer == nullptr) ? E_FAIL : S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CSceneManager::Uninit(void)
{
	if (m_pScene != nullptr)
	{ // シーンが生成されていれば終了処理
		m_pScene->Uninit();

		// カメラを参照しているオブジェクトを、シーン (カメラの所有者) より先に破棄
		CObject::ReleaseAll();

		m_pScene.reset();
	}

	// シーンの設定を破棄
	m_pSceneSetting.reset();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CSceneManager::Update(void)
{
	if (m_pScene == nullptr) return;

	// シーンの更新
	m_pScene->Update(CreateSceneContext());
}

//==================================================================================
// --- 現在のシーンのカメラ更新処理 ---
//==================================================================================
void CSceneManager::UpdateCamera(void)
{
	if (m_pScene == nullptr) return;

	m_pScene->GetCameraHolder()->Update();
}

//==================================================================================
// --- シーン変更処理 ---
//==================================================================================
HRESULT CSceneManager::ChangeScene(const CScene::MODE modeNext, std::unique_ptr<CSceneSetting> pSetting)
{
	// 現在のシーンの終了
	Uninit();

	// 全オブジェクトの破棄
	CObject::ReleaseAll();

	// 次のシーンの設定を保持 (シーンが存在する間は有効)
	m_pSceneSetting = std::move(pSetting);

	// シーンの生成
	CScene::Create(CreateSceneContext(), modeNext, m_pScene);
	return (m_pScene == nullptr) ? E_FAIL : S_OK;
}

//==================================================================================
// --- 描画コンテキストの作成処理 ---
//==================================================================================
ManagerContext::RenderContext CSceneManager::CreateRenderContext(void) const
{
	ManagerContext::RenderContext renderContext;		// 描画コンテキスト

	renderContext.pDevice = m_pRenderer->GetDevice();
	renderContext.pFocus = (m_pScene != nullptr) ? m_pScene->GetCameraHolder()->GetFocus() : nullptr;
	renderContext.pLcd = (m_pScene != nullptr) ? m_pScene->GetCameraHolder()->GetCamera(1) : nullptr;
	renderContext.pLight = m_pLight;
	renderContext.pTexture = CServiceLocator::GetTexture();
	renderContext.pShader = CServiceLocator::GetShader();
	renderContext.pXFile = CServiceLocator::GetXFile();
	renderContext.pDebugProc = CServiceLocator::GetDebugProc();

	return renderContext;
}

//==================================================================================
// --- シーンコンテキストの作成処理 ---
//==================================================================================
ManagerContext::SceneContext CSceneManager::CreateSceneContext(void)
{
	// メンバの描画コンテキストを最新にする (シーンが保持してもポインタは無効にならない)
	m_renderContext = CreateRenderContext();

	return ManagerContext::SceneContext
	{
		.pRenderContext = &m_renderContext,
		.pInputSystem = CInputSystem::GetInstance(),
		.pSound = m_pSound,
		.pTransition = m_pTransition,
		.TRANSITION_FRAME = m_nTransitionFrame,
		.pSceneSetting = m_pSceneSetting.get(),
	};
}
