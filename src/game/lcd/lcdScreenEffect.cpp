//==================================================================================
// 
// LCD用エフェクトクラスのソースファイル [lcdScreenEffect.cpp]
// Author : TENMA SAITO
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/lcd/lcdScreenEffect.h"
#include "core/serviceLocator.h"
#include "scene/sceneContext.h"
#include "render/texture.h"
#include "util/util.h"

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CLcdScreenEffect *CLcdScreenEffect::Create(const Vector3 &pos,
	const Vector2 &size, 
	const int nLife,
	const float fSpeed)
{
	return Util::Create<CLcdScreenEffect>(pos, size, nLife, fSpeed);
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CLcdScreenEffect::CLcdScreenEffect(const int nPriority)
{ // タイプ指定
	SetType(TYPE::LCD_SCREENEFFECT);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CLcdScreenEffect::~CLcdScreenEffect()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CLcdScreenEffect::Init(const Vector3 &pos,
	const Vector2 &size,
	const int nLife,
	const float fSpeed)
{ // 親クラスの初期化
	HRESULT hr = CObject2D::Init(pos, size);

	m_sizeDef = size;		// サイズ保存
	m_nLife = nLife;		// 寿命保存
	m_fSpeed = fSpeed;		// 速度保存
	m_fCosFrame = HALF_PI / m_nLife;		// 一フレーム当たりの増加値計算

	// LCD描画フラグを立てる
	SetRenderTarget(CMRTManager::TARGET::LCD);
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CLcdScreenEffect::Uninit(void)
{ // 親クラスの終了
	CObject2D::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CLcdScreenEffect::Update(const ManagerContext::RenderContext &context)
{
	float fCosValue = cosf(m_fCosFrame * m_nCounterFrame);		// コサインの値

	// サイズを縮小し、透明する
	SetSize(m_sizeDef * (1.0f + (m_fSpeed * m_nCounterFrame)));
	SetAlpha(fCosValue);

	m_nCounterFrame++;
	if (m_nCounterFrame >= m_nLife)
	{ // 寿命になったら終了
		Uninit();
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CLcdScreenEffect::Draw(const ManagerContext::RenderContext &context)
{ // 親クラスの描画
	CObject2D::Draw(context);
}