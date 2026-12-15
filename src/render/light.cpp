//==================================================================================
// 
// ライトクラスのソースファイル [light.cpp]
// Author : TENMA SAITO
// Date   : 2026/6/1
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "render/light.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "input/inputKeyboard.h"			// LIGHT_OPERABLE 有効時に使用
#include "debug/debugproc.h"
#include "debug/debug.h"
#include "math/vec3math.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
//#define LIGHT_OPERABLE		// 一番ライトを操作可能か

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr float DEFAULT_FOVY = 45.0f;	// 視野角
	constexpr float DEFAULT_ZN = 0.0f;		// 描画の最短距離
	constexpr float DEFAULT_ZF = 10000.0f;	// 描画の最長距離

	constexpr ConstColor LIGHT_DIFFUSE[] =		// 各ライトの拡散光
	{
		ConstColor(1.0f, 1.0f, 1.0f, 1.0f),
		ConstColor(0.7f, 0.7f, 0.7f, 1.0f),
		ConstColor(0.3f, 0.3f, 0.3f, 1.0f),
	};
	constexpr ConstVector3 LIGHT_DIRECTION[] =	// 各ライトの方向 (正規化前)
	{
		ConstVector3(0.0f, -0.5f, -0.4f),
		ConstVector3(-0.3f, 0.4f, 0.5f),
		ConstVector3(0.2f, 0.1f, 0.1f),
	};
	constexpr float LIGHT_ROT_SPEED = 0.05f;	// デバッグ操作時のライトの回転速度
}

//**********************************************************************************
// *** ライトのデバッグ処理クラス ***
//**********************************************************************************
class CLight::CDebugEntry : public IDebugEntry
{
public:
	explicit CDebugEntry(const CLight &owner) : m_owner(owner) {}
	void Update(const ManagerContext::RenderContext &context) override;

private:
	const CLight &m_owner;		// 所有者 (読み取り専用)
};

//==================================================================================
// --- デバッグ処理の更新 ---
//==================================================================================
void CLight::CDebugEntry::Update(const ManagerContext::RenderContext &)
{
	auto pProc = CServiceLocator::GetDebugProc();		// デバッグ表示へのポインタ
	pProc->Print("====== ライト ======\n");
	pProc->Print("垂直回転 ({:.2f}) [I/K]\n", m_owner.m_rot.z);
	pProc->Print("水平回転 ({:.2f}) [J/L]\n\n", m_owner.m_rot.y);
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CLight::CLight()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CLight::~CLight()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
void CLight::Init(void)
{
	// 定数配列の要素数はライトの数と一致させる
	static_assert(std::size(LIGHT_DIFFUSE) == DEFAULT_LIGHT_NUM);
	static_assert(std::size(LIGHT_DIRECTION) == DEFAULT_LIGHT_NUM);

	LPDIRECT3DDEVICE9 pDevice = CServiceLocator::GetDevice();		// デバイスへのポインタ

	// ライトの情報を初期化
	memset(&m_aLight[0], 0, sizeof(m_aLight));

	for (int nCntLight = 0; nCntLight < DEFAULT_LIGHT_NUM; nCntLight++)
	{ // ライトの数分設定
		D3DLIGHT9 &light = m_aLight[nCntLight];		// 設定するライト

		// ライトの種類を設定
		light.Type = D3DLIGHT_DIRECTIONAL;

		// ライトの拡散光を設定
		light.Diffuse = Color(LIGHT_DIFFUSE[nCntLight]);

		// ライトの方向を設定
		Vector3 vecDir = LIGHT_DIRECTION[nCntLight];		// ライトの方向ベクトル
		D3DXVec3Normalize(&vecDir, &vecDir);
		light.Direction = vecDir;

		// ライトを設定して有効にする
		pDevice->SetLight(nCntLight, &light);
		pDevice->LightEnable(nCntLight, TRUE);
	}

	// 操作するライトのインデックスを指定
	m_nIdxLight = 0;

	// デバッグ処理の生成
	m_pDebugEntry = std::make_unique<CDebugEntry>(*this);
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CLight::Uninit(void)
{ // デバッグ処理の破棄
	m_pDebugEntry.reset();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CLight::Update(void)
{
#ifdef LIGHT_OPERABLE
	LPDIRECT3DDEVICE9 pDevice = CServiceLocator::GetDevice();		// デバイスへのポインタ
	auto pKeyboard = CServiceLocator::GetInputKeyboard();			// キーボードへのポインタ
	Vector3 vecDir = m_aLight[m_nIdxLight].Direction;	// ライトの向き 

	// 縦回転
	if (pKeyboard->GetPress(DIK_J))
	{
		m_rot.y -= LIGHT_ROT_SPEED;
	}
	else if (pKeyboard->GetPress(DIK_L))
	{
		m_rot.y += LIGHT_ROT_SPEED;
	}

	// 横回転
	if (pKeyboard->GetPress(DIK_I))
	{
		m_rot.z += LIGHT_ROT_SPEED;
	}
	else if (pKeyboard->GetPress(DIK_K))
	{
		m_rot.z -= LIGHT_ROT_SPEED;
	}

	// ベクトルを求める
	vecDir = Vec3::Arc(1.0f, m_rot.y, m_rot.z);

	// 正規化
	D3DXVec3Normalize(&vecDir, &vecDir);
	m_aLight[m_nIdxLight].Direction = vecDir;

	// ライトを再設定
	pDevice->SetLight(m_nIdxLight, &m_aLight[m_nIdxLight]);
#endif
}