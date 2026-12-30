//==================================================================================
// 
// ステージ上のLCDから浮かび上がる3Dポリゴンクラスのソースファイル [stagePolygon3DByLcd.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/3d/stagePolygon3DByLcd.h"
#include "object/2d/object2DLcd.h"
#include "game/stage/stage.h"
#include "scene/sceneContext.h"
#include "effect/particle.h"
#include "core/serviceLocator.h"
#include "sound/sound.h"
#include "render/texture.h"
#include "util/util.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr int RISE_FRAME = 60;		// 浮かび上がるまでの時間 (フレーム)
	constexpr int SINK_FRAME = 60;		// 沈みきるまでの時間 (フレーム)
	constexpr float WAVE_HEIGHT = 5.0f;	// 上下に揺れる幅
	constexpr float WAVE_SPEED = 0.04f;	// 上下に揺れる速さ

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
CStagePolygon3DByLcd *CStagePolygon3DByLcd::Create(const LCD &lcd,
	const float fHeight,
	const Vector3 &rot,
	CStage *pStage)
{
	return Util::Create<CStagePolygon3DByLcd>(lcd, fHeight, rot, pStage);
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CStagePolygon3DByLcd::CStagePolygon3DByLcd(const int nPriority) : CObject3D(nPriority)
{ // タイプを指定
	SetType(TYPE::STAGE_POLYGON_3D_BY_LCD);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CStagePolygon3DByLcd::~CStagePolygon3DByLcd()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CStagePolygon3DByLcd::Init(const LCD &lcd,
	const float fHeight,
	const Vector3 &rot,
	CStage *pStage)
{ // ステージありきのクラスの為、nullの場合失敗
	if (pStage == nullptr) return E_FAIL;

	m_fHeight = fHeight;		// 浮かせる高さを保存

	Vector3 pos = VECTOR3_NULL;					// 3D空間上の座標 (LCDの面から浮かび上がらせる)
	Vector2 size = VECTOR2_NULL;				// 3D空間上のサイズ
	const Vector3 &posOnLcd = lcd.pos;					// LCD上の座標
	const Vector2 &sizeOnLcd = lcd.size;				// LCD上のサイズ
	const Vector2 &sizeLcd = lcd.lcdSize;				// LCDのサイズ
	const Vector2 *pStageSize = pStage->GetSize();		// ステージのサイズ

	// LCD基準の座標を割合に変換
	pos.x = posOnLcd.x / sizeLcd.x;
	pos.z = posOnLcd.y / sizeLcd.y;

	// 求めた割合を3D空間に変換
	pos.x = (pos.x * pStageSize->x) - (pStageSize->x * 0.5f);
	pos.z = (pos.z * -pStageSize->y) + (pStageSize->y * 0.5f);
	
	// LCD基準のサイズを比率に変換後、3D空間のサイズを求める
	size.x = (lcd.size.x / sizeLcd.x) * pStageSize->x;
	size.y = (lcd.size.y / sizeLcd.y) * pStageSize->y;
	
	// 親クラスの初期化 + 親設定
	HRESULT hr = CObject3D::Init(pos, rot, size, false);
	SetParent(pStage->GetMatrix());

	// 出現時のパーティクルを生成
	CreateParticle(pStage);

	// 出現音を再生
	CServiceLocator::GetSound()->Play(CSound::LABEL::SE_SPAWN);
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CStagePolygon3DByLcd::Uninit(void)
{
	if (m_pShadow != nullptr)
	{ // LCD側の影も破棄
		m_pShadow->Uninit();
		m_pShadow = nullptr;
	}

	// 親クラスの終了
	CObject3D::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CStagePolygon3DByLcd::Update(const ManagerContext::RenderContext &context)
{
	if (m_bDespawn)
	{ // 消滅中なら沈ませる
		UpdateDespawn();
		return;
	}

	// 高さを適用
	Vector3 pos = *GetPosition();
	pos.y = CalcHeight();
	SetPosition(pos);
}

//==================================================================================
// --- 消滅開始処理 ---
//==================================================================================
void CStagePolygon3DByLcd::Despawn(void)
{
	if (m_bDespawn) return;		// 既に消滅中なら何もしない

	m_fDespawnHeight = GetPosition()->y;		// 今の高さから沈ませる
	m_fSinkHeight = -GetSize()->y * 0.5f;		// 上端までLCDの面に隠れる高さ
	m_nCounterDespawn = 0;
	m_bDespawn = true;

	// 消滅時のパーティクルを生成
	CreateParticle(CStage::Find());
}

//==================================================================================
// --- パーティクルの生成処理 ---
//==================================================================================
void CStagePolygon3DByLcd::CreateParticle(CStage *pStage) const
{
	if (pStage == nullptr) return;

	// ポリゴンの真下の、LCDの面から発生させる
	CParticle::Setting setting = {};
	setting.pos = Vector3(GetPosition()->x, 0.0f, GetPosition()->z);
	setting.posVariation = Vector3(GetSize()->x, 0.0f, GetSize()->y);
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
float CStagePolygon3DByLcd::CalcHeight(void) const
{
	const int nFrame = GetCounterFrame();		// 生成からのフレーム数
	if (nFrame < RISE_FRAME)
	{ // 一定の速さで浮かび上がる
		const float fTime = static_cast<float>(nFrame) / RISE_FRAME;		// 経過の割合
		return m_fHeight * fTime;
	}

	// ゆっくり上下に揺らす
	return m_fHeight + sinf((nFrame - RISE_FRAME) * WAVE_SPEED) * WAVE_HEIGHT;
}

//==================================================================================
// --- 消滅処理 ---
//==================================================================================
void CStagePolygon3DByLcd::UpdateDespawn(void)
{ // 一定の速さで、LCDの面より下まで沈む
	const float fTime = static_cast<float>(m_nCounterDespawn) / SINK_FRAME;		// 経過の割合
	Vector3 pos = *GetPosition();
	pos.y = m_fDespawnHeight + (m_fSinkHeight - m_fDespawnHeight) * fTime;
	SetPosition(pos);

	m_nCounterDespawn++;
	if (m_nCounterDespawn > SINK_FRAME)
	{ // 沈みきったら消す
		Uninit();
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CStagePolygon3DByLcd::Draw(const ManagerContext::RenderContext &context)
{
	LPDIRECT3DDEVICE9 pDevice = context.pDevice;		// デバイスへのポインタ
	DWORD dwLighting;		// 現在のライティングフラグ

	// ライティングを無効化し、αテストを有効化 (透明な部分が奥の物を隠さないようにする)
	pDevice->GetRenderState(D3DRS_LIGHTING, &dwLighting);
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
	pDevice->SetRenderState(D3DRS_ALPHAREF, DEFAULT_ALPHA_REF);

	// 親クラスの描画
	CObject3D::Draw(context);

	// レンダーステートを元に戻す
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);
	pDevice->SetRenderState(D3DRS_LIGHTING, dwLighting);
}
