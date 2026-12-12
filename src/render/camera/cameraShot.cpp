//==================================================================================
// 
// カメラの一時遷移管理クラスのソースファイル [cameraShot.cpp]
// Author : TENMA SAITO
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "render/camera/cameraShot.h"
#include "render/camera/cameraTransition.h"
#include "util/util.h"

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CCameraShot *CCameraShot::Create(CCameraHolder *pHolder,
	CCamera *pStart,
	CCamera *pEnd,
	const int nTransFrameOutbound,
	const int nTransFrameInbound,
	const int nWaitFrame)
{
	return Util::Create<CCameraShot>(pHolder,
		pStart, 
		pEnd, 
		nTransFrameOutbound,
		nTransFrameInbound,
		nWaitFrame);
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CCameraShot::CCameraShot() : CObject(FIRST_PRIORITY)
{ // タイプ指定
	SetType(TYPE::CAMERA_SHOT);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CCameraShot::~CCameraShot()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CCameraShot::Init(CCameraHolder *pHolder,
	CCamera *pStart,
	CCamera *pEnd,
	const int nTransFrameOutbound,
	const int nTransFrameInbound,
	const int nWaitFrame)
{ // 引数を保存
	m_pHolder = pHolder;
	m_pStart = pStart;
	m_pEnd = pEnd;
	m_nTransFrameOutbound = nTransFrameOutbound;
	m_nTransFrameInbound = nTransFrameInbound;
	m_nWaitFrame = nWaitFrame;

	// nullptr参照を防止
	if (pHolder == nullptr || pStart == nullptr || pEnd == nullptr) return E_POINTER;

	// カメラの往路遷移
	if (CCameraTransition::Create(m_pHolder, m_pStart, m_pEnd, m_nTransFrameOutbound) == nullptr)
	{ // 生成失敗
		return E_FAIL;
	}

	// 成功
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CCameraShot::Uninit(void)
{ // 終了
	CObject::Release();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CCameraShot::Update(const ManagerContext::RenderContext &context)
{
	if (m_nCountFrame >= m_nTransFrameOutbound + m_nWaitFrame)
	{ // フレームカウントが往路 + 待機フレーム分経過した場合、復路遷移開始 + 終了
		CCameraTransition::Create(m_pHolder, m_pEnd, m_pStart, m_nTransFrameInbound);
		Uninit();
		return;
	}

	m_nCountFrame++;		// フレームカウント増加
}