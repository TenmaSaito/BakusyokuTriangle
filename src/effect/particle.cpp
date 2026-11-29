//==================================================================================
// 
// パーティクルクラスのソースファイル [particle.cpp]
// Author : TENMA SAITO
// Date   : 2026/8/24
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "effect/particle.h"
#include "core/manager.h"
#include "render/renderer.h"
#include "render/texture.h"
#include "math/matrix.h"
#include "math/vec2math.h"
#include "math/vec3math.h"
#include "math/rand.h"
#include "effect/particleSystem.h"
#include "render/instancingEffect.h"
#include "scene/game.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr int MIN_EFFECT_LIFE = 3;		// エフェクトを生成する最低体力
	constexpr int PERCENT_MAX = 100;		// 生成確率の最大値 (%)
}

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
constexpr float SCALE_DECREASE = -0.03f;		// スケール減少値

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CParticle *CParticle::Create(const Setting &setting)
{
	CParticle *pParticle = new CParticle;		// 生成したパーティクルへのポインタ
	if (pParticle != nullptr)
	{ // 生成出来ていれば、初期化処理
		pParticle->Init(setting);
	}

	return pParticle;
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CParticle::CParticle(const int nPriority) : CObject(nPriority)
{ // タイプを指定
	SetType(TYPE::PARTICLE);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CParticle::~CParticle()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CParticle::Init(const Setting &setting)
{ // 引数の値を保存
	m_setting = setting;
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CParticle::Uninit(void)
{ // オブジェクト解放
	CObject::Release();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CParticle::Update(const ManagerContext::RenderContext &context)
{
	CRand *pRand = CRand::GetInstance();		// 乱数生成インスタンス
	int nNumEffectVariation = 0;		// 生成数のぶれ

	// 無効化されていればスキップ
	if (m_bEnable == false) return;

	// テクスチャと合成方法が一致する共有インスタンシングエフェクトを取得 (無ければ生成)
	CParticleSystem *pSystem = CParticleSystem::GetInstance();		// パーティクル管理
	CInstancingEffect *pInst = (pSystem != nullptr) ? pSystem->GetRenderer(m_nIdxTexture, m_setting.bEnableAlphaBlending) : nullptr;

	if (m_setting.nNumEffectVariation != 0)
	{ // 生成数のぶれを計算
		nNumEffectVariation = pRand->Generate(-m_setting.nNumEffectVariation, m_setting.nNumEffectVariation);
	}

	for (int nCntEffect = 0; nCntEffect < m_setting.nNumEffectFrame + nNumEffectVariation; nCntEffect++)
	{ // エフェクト生成
		if (pInst == nullptr) break;
		if (m_setting.nLife < MIN_EFFECT_LIFE) continue;
		if (m_setting.nPercent != 0 && rand() % PERCENT_MAX >= m_setting.nPercent) continue;

		// 体力の最大値を計算
		int nLifeMax = (m_setting.nEffectLifeMax != 0) ? m_setting.nEffectLifeMax : m_setting.nLife - 1;

		Vector3 posVariation = Vec3::Random(-m_setting.posVariation * 0.5f, m_setting.posVariation * 0.5f);
		Vector3 moveVariation = Vec3::Random(-m_setting.moveVariation * 0.5f, m_setting.moveVariation * 0.5f);
		Vector2 scaleVariation = Vec2::Random(-m_setting.scaleVariation * 0.5f, m_setting.scaleVariation * 0.5f);
		float fRadius = (m_setting.scale.x + scaleVariation.x) * 0.5f;		// 半径 (サイズの半分)

		// インスタンシングエフェクトを生成 (半径は毎フレーム元の大きさ * SCALE_DECREASE ずつ縮む)
		pInst->Set(m_setting.pos + posVariation,
			m_setting.move + moveVariation,
			m_setting.color,
			fRadius,
			pRand->Generate(1, nLifeMax),
			fRadius * -SCALE_DECREASE);
	}

	m_setting.nLife--;		// 寿命を減らす
	if (m_setting.nLife <= 0)
	{ // 寿命が尽きて、自身を参照するエフェクトがなくなった場合、終了
		Uninit();
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CParticle::Draw(const ManagerContext::RenderContext &context)
{
	LPDIRECT3DDEVICE9 pDevice = context.pDevice;		// デバイスへのポインタ
	D3DXMATRIX mtxTrans;		// 計算用マトリックス
	D3DXMATRIX mtxView;			// ビューマトリックスの取得用

	// カメラのビューマトリックスを取得 
	pDevice->GetTransform(D3DTS_VIEW, &mtxView);

	// ワールドマトリックスの初期化
	D3DXMatrixIdentity(&m_mtxWorld);

	// マトリックスの逆行列を求める
	D3DXMatrixInverse(&m_mtxWorld, NULL, &mtxView);

	// 逆行列によって入ってしまった位置情報を初期化
	m_mtxWorld._41 = 0.0f;
	m_mtxWorld._42 = 0.0f;
	m_mtxWorld._43 = 0.0f;

	if (m_pMtxParent != nullptr)
	{ // 親が存在する場合、マトリックスを掛け合わせる
		D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, m_pMtxParent);
	}
}