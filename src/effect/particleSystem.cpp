//==================================================================================
//
// パーティクル管理クラスのソースファイル [particleSystem.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "effect/particleSystem.h"
#include "render/instancingEffect.h"
#include "util/util.h"

//==================================================================================
// --- インスタンス取得処理 (無ければ生成) ---
//==================================================================================
CParticleSystem *CParticleSystem::GetInstance(void)
{
	CParticleSystem *pSystem = CObject::FindAnyObjectByType<CParticleSystem>(PARTICLE_SYSTEM_PRIORITY);
	if (pSystem == nullptr)
	{ // まだ無ければ生成
		pSystem = Util::Create<CParticleSystem>();
	}

	return pSystem;
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CParticleSystem::CParticleSystem(const int nPriority) : CObject(nPriority)
{ // タイプ指定
	SetType(TYPE::PARTICLE);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CParticleSystem::~CParticleSystem()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CParticleSystem::Init(void)
{
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CParticleSystem::Uninit(void)
{ // 所有するエフェクトを破棄
	m_vpRenderer.clear();

	// 親クラスの終了
	CObject::Release();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CParticleSystem::Update(const ManagerContext::RenderContext &context)
{ // Setが無いフレームも寿命を進める為、毎フレーム全て更新
	for (auto &pRenderer : m_vpRenderer)
	{
		pRenderer->Update();
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CParticleSystem::Draw(const ManagerContext::RenderContext &context)
{
	for (auto &pRenderer : m_vpRenderer)
	{
		pRenderer->Draw(context);
	}
}

//==================================================================================
// --- テクスチャと合成方法が一致するエフェクトの取得処理 (無ければ生成) ---
//==================================================================================
CInstancingEffect *CParticleSystem::GetRenderer(const int nIdxTexture,
	const bool bAddBlend,
	const int nLifeEffect,
	const int nMaxEffect)
{
	// 既にあればそれを返す
	CInstancingEffect *pRenderer = Find(nIdxTexture, bAddBlend);
	if (pRenderer != nullptr) return pRenderer;

	// 新規生成
	auto pCreate = CInstancingEffect::Create(0.0f, nLifeEffect, nMaxEffect);
	if (pCreate == nullptr) return nullptr;

	// 設定して所有
	pCreate->BindTexture(nIdxTexture);
	pCreate->SetEnableAddBlend(bAddBlend);
	m_vpRenderer.push_back(std::move(pCreate));

	return m_vpRenderer.back().get();
}

//==================================================================================
// --- テクスチャと合成方法が一致するエフェクトの検索処理 ---
//==================================================================================
CInstancingEffect *CParticleSystem::Find(const int nIdxTexture, const bool bAddBlend) const
{
	for (auto &pRenderer : m_vpRenderer)
	{ // 一致するものを探す
		if (pRenderer->GetTexture() == nIdxTexture && pRenderer->IsAddBlend() == bAddBlend)
		{ // 見つかった
			return pRenderer.get();
		}
	}

	return nullptr;
}

//==================================================================================
// --- 全エフェクトの総数取得処理 ---
//==================================================================================
int CParticleSystem::GetNumEffect(void) const
{
	int nNum = 0;		// 総数

	for (auto &pRenderer : m_vpRenderer)
	{
		nNum += pRenderer->GetNumEffect();
	}

	return nNum;
}