//==================================================================================
// 
// カメラのパンチイン管理クラスのソースファイル [cameraPunchIn.cpp]
// Author : TENMA SAITO
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "render/camera/cameraPunchIn.h"
#include "util/util.h"
#include "render/camera/camera.h"

//==================================================================================
// --- 生成処理 (座標指定) ---
//==================================================================================
CCameraPunchIn *CCameraPunchIn::Create(CCamera *pCamera, const Vector3 &punchPosV, const int nFrame)
{
	return Util::Create<CCameraPunchIn>(pCamera, punchPosV, nFrame);
}

//==================================================================================
// --- 生成処理 (距離指定) ---
//==================================================================================
CCameraPunchIn *CCameraPunchIn::Create(CCamera *pCamera, const float fLengthZoom, const int nFrame)
{
	Vector3 punchPosV;		// 設定座標

	// 注視点との線形補間で位置を計算
	D3DXVec3Lerp(&punchPosV, pCamera->GetPosV(), pCamera->GetPosR(), fLengthZoom);
	return Create(pCamera, punchPosV, nFrame);
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CCameraPunchIn::CCameraPunchIn() : CObject(CAMERA_PUNCH_PRIORITY)
{ // タイプ指定
	SetType(TYPE::CAMERA_PUNCH);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CCameraPunchIn::~CCameraPunchIn()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CCameraPunchIn::Init(CCamera *pCamera, const Vector3 &punchPosV, const int nFrame)
{ // null参照防止
	if (pCamera == nullptr) return E_POINTER;

	m_pCamera = pCamera;				// カメラを保存
	m_posV = *pCamera->GetPosV();		// 初期位置を保存
	m_punchPosV = punchPosV;			// 設定位置を保存
	m_nLife = nFrame;					// 寿命を保存
	m_fFrameValue = 1.0f / static_cast<float>(nFrame);		// 一フレーム当たりの増加量を求める

	// 視点を設定
	m_pCamera->SetPosV(punchPosV);
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CCameraPunchIn::Uninit(void)
{ // 終了
	CObject::Release();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CCameraPunchIn::Update(const ManagerContext::RenderContext &context)
{
	float fTime = m_fFrameValue * m_nCounterFrame;		// 現在の補間値
	Vector3 posV = VECTOR3_NULL;	// 新しい視点

	// 視点を設定
	m_pCamera->SetPosV(*D3DXVec3Lerp(&posV, &m_punchPosV, &m_posV, fTime));

	m_nCounterFrame++;
	if (m_nCounterFrame >= m_nLife)
	{ // 寿命が来たら終了
		Uninit();
	}
}
