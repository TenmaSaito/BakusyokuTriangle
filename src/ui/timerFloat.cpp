//==================================================================================
// 
// LCDから浮かび上がるタイマー表示クラスのソースファイル [timerFloat.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "ui/timerFloat.h"
#include "ui/timer.h"
#include "game/stage/stage.h"
#include "scene/sceneContext.h"
#include "object/3d/stageNumber3DByLcd.h"
#include "effect/particle.h"
#include "core/serviceLocator.h"
#include "sound/sound.h"
#include "render/texture.h"
#include "render/renderer.h"
#include "util/util.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr float FLOAT_HEIGHT = 40.0f;		// 浮かせる高さ
	constexpr int RISE_FRAME = 60;				// 浮かび上がるまでの時間 (フレーム)
	constexpr int SINK_FRAME = 60;				// 沈みきるまでの時間 (フレーム)
	constexpr float WAVE_HEIGHT = 5.0f;			// 上下に揺れる幅
	constexpr float WAVE_SPEED = 0.04f;			// 上下に揺れる速さ
	const Vector3 NUMBER_ROT = Vector3(0.97f, 0.0f, 0.0f);		// 数字の角度 (プレイヤーカメラのほぼ正面を向く)
	const Color LCD_SHADOW_COLOR = Color(0.0f, 0.0f, 0.0f, 0.3f);	// 影にするLCD側の数値の色

	// 出現・消滅時パーティクル
	const Vector3 PARTICLE_MOVE = VECTOR3_ONE * 0.1f;				// 移動量
	const Vector3 PARTICLE_MOVE_VARIATION = VECTOR3_ONE * 10.0f;	// 移動量のぶれ
	const Vector2 PARTICLE_SCALE = Vector2(50.0f, 50.0f);		// 大きさ
	const Color PARTICLE_COLOR = Color(1.0f, 1.0f, 0.7f, 0.5f);	// 色
	constexpr int PARTICLE_LIFE = 120;			// 体力
	constexpr int PARTICLE_NUM_PER_FRAME = 3;	// 1フレームの生成数
}

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CTimerFloat *CTimerFloat::Create(CTimer *pTimer, CStage *pStage)
{ // null参照防止
	if (Util::IsAnyNullptr(pTimer, pStage)) return nullptr;

	CTimerFloat *pTimerFloat = new CTimerFloat;		// 生成したオブジェクトへのポインタ
	if (pTimerFloat != nullptr)
	{ // 初期化処理
		pTimerFloat->Init(pTimer, pStage);
	}

	return pTimerFloat;
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CTimerFloat::CTimerFloat(const int nPriority) : CObject(nPriority)
{ // タイプを指定
	SetType(TYPE::TIMER_FLOAT);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CTimerFloat::~CTimerFloat()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CTimerFloat::Init(CTimer *pTimer, CStage *pStage)
{
	if (Util::IsAnyNullptr(pTimer, pStage)) return E_FAIL;
	
	m_pTimer = pTimer;

	for (int nCntDigit = 0; nCntDigit < pTimer->GetNumDigit(); nCntDigit++)
	{
		CStageNumber3DByLcd::LCD lcd = {};		// 設置情報
		auto pNumber3D = std::make_unique<CStageNumber3DByLcd>();
		if (pNumber3D == nullptr) continue;

		// LCD情報設定
		lcd.pos = *pTimer->GetNumberPosition(nCntDigit);
		lcd.size = *pTimer->GetNumberSize(nCntDigit);
		lcd.lcdSize = SCREEN_SIZE;

		// 浮かび上がる数値オブジェクトを初期化
		HRESULT hr = pNumber3D->Init(lcd, 
			0.0f,
			NUMBER_ROT,
			pStage,
			pTimer->GetNumberValue(nCntDigit));
		pNumber3D->BindTexture(pTimer->GetTextureIndex());
		if (FAILED(hr)) continue;

		// 配列に追加
		m_vpNumber3D.push_back(std::move(pNumber3D));
	}

	// LCD側を影にする
	m_pTimer->SetColor(LCD_SHADOW_COLOR);

	// 出現時のパーティクルを生成
	CreateParticle();

	// 出現音を再生
	CServiceLocator::GetSound()->Play(CSound::LABEL::SE_SPAWN);
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CTimerFloat::Uninit(void)
{
	for (auto &pNumber3D : m_vpNumber3D)
	{ // 数値オブジェクト破棄
		SafeUniqueUninit(pNumber3D);
	}
	m_vpNumber3D.clear();

	if (m_pTimer != nullptr)
	{ // LCD側も破棄
		m_pTimer->Uninit();
		m_pTimer = nullptr;
	}

	CObject::Release();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CTimerFloat::Update(const ManagerContext::RenderContext &context)
{ 
	float fHeight = m_bDespawn ? CalcDespawnHeight() : CalcHeight();		// 今のフレームの数値の高さ
	const int nNumDigit = static_cast<int>(m_vpNumber3D.size());		// 桁数

	for (int nCntNumber = 0; nCntNumber < nNumDigit; nCntNumber++)
	{ // 高さと値を適用
		Vector3 pos = m_vpNumber3D[nCntNumber]->GetPosition();
		pos.y = fHeight;
		m_vpNumber3D[nCntNumber]->SetPosition(pos);

		const int nDigit = m_pTimer->GetNumberValue(nCntNumber);		// この桁の値
		if (m_vpNumber3D[nCntNumber]->GetNumber() != nDigit)
		{ // 値が変わった時だけ頂点を更新
			m_vpNumber3D[nCntNumber]->SetNumber(nDigit);
		}
	}

	if (m_bDespawn)
	{ // 消滅演出を進める
		m_nCounterDespawn++;
		if (m_nCounterDespawn > SINK_FRAME)
		{ // 沈みきったら消す
			Uninit();
		}
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CTimerFloat::Draw(const ManagerContext::RenderContext &context)
{
	LPDIRECT3DDEVICE9 pDevice = context.pDevice;		// デバイスへのポインタ
	DWORD dwLighting;		// 現在のライティングフラグ

	// ライティングを無効化し、αテストを有効化
	pDevice->GetRenderState(D3DRS_LIGHTING, &dwLighting);
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
	pDevice->SetRenderState(D3DRS_ALPHAREF, DEFAULT_ALPHA_REF);

	for (auto &pNumber : m_vpNumber3D)
	{ // 各桁を描画
		pNumber->Draw();
	}

	// レンダーステートを元に戻す
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);
	pDevice->SetRenderState(D3DRS_LIGHTING, dwLighting);
}

//==================================================================================
// --- 消滅開始処理 ---
//==================================================================================
void CTimerFloat::Despawn(void)
{
	if (m_bDespawn) return;		// 既に消滅中なら何もしない

	m_fDespawnHeight = CalcHeight();		// 今の高さから沈ませる
	m_fSinkHeight = 0.0f;
	for (const auto &pNumber3D : m_vpNumber3D)
	{ // 数字の上端までLCDの面に隠れる高さを求める
		m_fSinkHeight = (std::min)(m_fSinkHeight, -pNumber3D->GetSize().y * 0.5f);
	}

	m_nCounterDespawn = 0;
	m_bDespawn = true;

	// 消滅時のパーティクルを生成
	CreateParticle();
}

//==================================================================================
// --- パーティクルの生成処理 ---
//==================================================================================
void CTimerFloat::CreateParticle(void) const
{
	CStage *pStage = CStage::Find();		// ステージ
	if (pStage == nullptr || m_vpNumber3D.empty()) return;

	const Vector3 &posFirst = m_vpNumber3D.front()->GetPosition();		// 端の桁の位置
	const Vector3 &posLast = m_vpNumber3D.back()->GetPosition();		// 反対の端の桁の位置
	const Vector2 &size = m_vpNumber3D.front()->GetSize();				// 1桁のサイズ

	// 数字の並び全体の、LCDの面から発生させる
	CParticle::Setting setting = {};
	setting.pos = Vector3((posFirst.x + posLast.x) * 0.5f, 0.0f, posFirst.z);
	setting.posVariation = Vector3(fabsf(posLast.x - posFirst.x) + size.x, 0.0f, size.y);
	setting.move = PARTICLE_MOVE;
	setting.scale = PARTICLE_SCALE;
	setting.color = PARTICLE_COLOR;
	setting.nLife = PARTICLE_LIFE;
	setting.nNumEffectFrame = PARTICLE_NUM_PER_FRAME;
	setting.moveVariation = PARTICLE_MOVE_VARIATION;

	const Matrix *pMtxStage = pStage->GetMatrix();
	CParticle *pParticle = CParticle::Create(setting);
	pParticle->BindTexture(CServiceLocator::GetTexture()->Register("data/TEXTURE/effect/effect200.png"));
	pParticle->SetParent(pMtxStage);
	pParticle = CParticle::Create(setting);
	pParticle->BindTexture(CServiceLocator::GetTexture()->Register("data/TEXTURE/effect/effect201.png"));
	pParticle->SetParent(pMtxStage);
}

//==================================================================================
// --- 高さの計算処理 ---
//==================================================================================
float CTimerFloat::CalcHeight(void) const
{
	const int nFrame = GetCounterFrame();		// 生成からのフレーム数
	if (nFrame < RISE_FRAME)
	{ // 一定の速さで浮かび上がる
		const float fTime = static_cast<float>(nFrame) / RISE_FRAME;		// 経過の割合
		return FLOAT_HEIGHT * fTime;
	}

	// ゆっくり上下に揺らす
	return FLOAT_HEIGHT + sinf((nFrame - RISE_FRAME) * WAVE_SPEED) * WAVE_HEIGHT;
}

//==================================================================================
// --- 消滅中の高さの計算処理 ---
//==================================================================================
float CTimerFloat::CalcDespawnHeight(void) const
{ // 一定の速さで、LCDの面より下まで沈む
	const float fTime = static_cast<float>(m_nCounterDespawn) / SINK_FRAME;		// 経過の割合
	return m_fDespawnHeight + (m_fSinkHeight - m_fDespawnHeight) * fTime;
}
