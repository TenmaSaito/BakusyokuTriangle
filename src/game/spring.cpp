//==================================================================================
//
// バネクラスのソースファイル [spring.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/spring.h"
#include "scene/sceneContext.h"
#include "core/serviceLocator.h"
#include "input/inputMouse.h"
#include "game/player/player.h"
#include "game/stage/stage.h"
#include "scene/sceneContext.h"
#include "lcd/lcdScreenEffect.h"
#include "effect/particle.h"
#include "render/texture.h"
#include "render/camera/camera.h"
#include "sound/sound.h"
#include "math/vec3math.h"
#include "math/vec2math.h"
#include "util/util.h"
#include "debug/debug.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr int SPAWN_FRAME = 90;		// 出現演出の合計フレーム
	constexpr float SPAWN_LERP_SPD = 1.0f / SPAWN_FRAME;		// プレイヤー出現時の線形補間速度

	// 出現時パーティクル
	const Vector3 PARTICLE_POS_VARIATION = Vector3(100.0f, 0.0f, 100.0f);	// 発生位置のぶれ
	const Vector3 PARTICLE_MOVE = VECTOR3_ONE * 0.1f;				// 移動量
	const Vector3 PARTICLE_MOVE_VARIATION = VECTOR3_ONE * 10.0f;	// 移動量のぶれ
	const Vector2 PARTICLE_SCALE = Vector2(50.0f, 50.0f);		// 大きさ
	const Color PARTICLE_COLOR = Color(1.0f, 1.0f, 0.7f, 0.5f);	// 色
	constexpr int PARTICLE_LIFE = 120;			// 体力
	constexpr int PARTICLE_NUM_PER_FRAME = 60;	// 1フレームの生成数

	constexpr float MIN_BOUNCE_POWER = 0.1f;		// 跳ね返す力の最小値
	constexpr int BOUNCE_UNCLAMP_FRAME = 5;		// 跳ね返した後、プレイヤーの最大速度制限を解除するフレーム数
	constexpr int BOUNCE_STAGE_STOP_FRAME = 5;		// 跳ね返した後、ステージの更新(傾き)を止めるフレーム数
	constexpr float DEBUG_RAY_LENGTH = 10000.0f;		// マウス操作用のレイの長さ
	constexpr float DEBUG_RAY_EPSILON = 0.0001f;		// レイが床と平行とみなす閾値
	constexpr float DEBUG_ROT_DIVISOR = 100.0f;		// マウスの移動量を回転量に変換する除数
}

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CSpring *CSpring::Create(const Vector3 &pos,
	const Vector3 &vec,
	const float fPower)
{
	return Util::Create<CSpring>(pos, vec, fPower);
}

//**********************************************************************************
// *** バネのデバッグ処理クラス ***
//**********************************************************************************
class CSpring::CDebugEntry : public IDebugEntry
{
public:
	explicit CDebugEntry(CSpring &owner) : m_owner(owner) {}
	void Update(const ManagerContext::RenderContext &context) override;

private:
	CSpring &m_owner;		// 所有者 (マウス操作で位置・向きを書き換える)
};

//==================================================================================
// --- デバッグ処理の更新 ---
//==================================================================================
void CSpring::CDebugEntry::Update(const ManagerContext::RenderContext &context)
{ // マウスでバネを移動・回転
	CCamera *pFocus = context.pFocus;		// 現在のシーンのフォーカス中カメラ
	if (pFocus == nullptr) return;

	CInputMouse *pMouse = CServiceLocator::GetInputMouse();
	Vector3 ray = pFocus->GetRayToScreen(pMouse->GetPositionInClient());
	if (m_owner.IsHitByRay(*pFocus->GetPosV(), ray, DEBUG_RAY_LENGTH)
		&& fabsf(ray.y) > DEBUG_RAY_EPSILON)
	{
		if (pMouse->GetPress(CInputMouse::KEY::LEFT))
		{
			float t = -pFocus->GetPosV()->y / ray.y;
			if (t > 0.0f)
			{ // マウスで移動
				Vector3 pos = VECTOR3_NULL;
				pos.x = pFocus->GetPosV()->x + t * ray.x;
				pos.z = pFocus->GetPosV()->z + t * ray.z;
				m_owner.SetPosition(pos);
			}
		}
		else if (pMouse->GetPress(CInputMouse::KEY::RIGHT))
		{
			float fValue = static_cast<float>(pMouse->GetMove(CInputMouse::SLOPE::LR)) / DEBUG_ROT_DIVISOR;
			Vector3 rot = *m_owner.GetRotation();
			rot.y += fValue;
			m_owner.SetRotation(rot);
			m_owner.m_vec = Vec3::Direction(rot);
		}
	}
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CSpring::CSpring(const int nPriority) : CObjectX(nPriority)
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CSpring::~CSpring()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CSpring::Init(const Vector3 &pos,
	const Vector3 &vec,
	const float fPower)
{ // 引数を保存
	m_vec = Vec3::Normalize(vec);
	m_fPower = fPower;
	
	// 初期化
	HRESULT hr = CObjectX::Init("data/MODEL/balanceball.x", pos, Vec3::VectorToRotation(vec));
	m_fRadius = GetRadius();		// 半径取得

	// 画面下に配置
	m_posSpawned = pos;
	m_posSpawn = m_posSpawned;
	m_posSpawn.y = m_posSpawned.y - m_fRadius;
	SetPosition(m_posSpawn);

	// デバッグ処理の生成
	m_pDebugEntry = std::make_unique<CDebugEntry>(*this);
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CSpring::Uninit(void)
{ // デバッグ処理の破棄
	m_pDebugEntry.reset();

	if (m_pPlayer != nullptr)
	{ // プレイヤーの監視を終了する
		m_pPlayer->RemoveObserver(this);
	}

	// 親クラスの終了
	CObjectX::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CSpring::Update(const ManagerContext::RenderContext &context)
{
	if (m_nCounterSpawn < SPAWN_FRAME)
	{
		if (m_bDespawn == false)
		{ // プレイヤーを下から出現させる
			UpdateSpawn();
		}
		else
		{ // プレイヤーを下に消滅させる
			UpdateDespawn();
		}
		return;
	}

	if (m_pPlayer == nullptr)
	{ // null参照防止の為、ポインタを検索
		CPlayer *pPlayer = CPlayer::Find();
		if (pPlayer == nullptr) return;

		m_pPlayer = pPlayer;		// ポインタ保存

		// プレイヤー死亡後にポインタを保持し続けるのを防ぐため、監視
		m_pPlayer->AddObserver(this);
	}

	if (m_pStage == nullptr)
	{ // null参照防止の為、ポインタを検索
		CStage *pStage = CStage::Find();
		if (pStage == nullptr) return;

		m_pStage = pStage;		// ポインタ保存
	}

	Vector3 pos = *GetPosition();
	const Vector3 *pPosPlayer = m_pPlayer->GetPosition();
	float fRadiusAll = m_fRadius + m_pPlayer->GetRadius();	// 合計半径
	Vector3 posCollision = VECTOR3_NULL;		// 衝突点
	Vector3 vecToPlayer = *pPosPlayer - pos;	// プレイヤーへのベクトル
	Vector3 vecToCollision;						// 中心から衝突点へのベクトル
	Vector3 vecMove =*m_pPlayer->GetMove();		// プレイヤーの移動ベクトル
	Vector3 vecReflect;							// 反射ベクトル

	// Vec3からY軸情報を削除
	vecToPlayer.y = 0.0f;
	vecMove.y = 0.0f;

	float fLengthToPlayer = D3DXVec3Length(&vecToPlayer);		// プレイヤーとの距離
	if (fLengthToPlayer > fRadiusAll)
	{ // 衝突していなければ、スキップ
		m_bContact = false;
		return;
	}
	else if (fLengthToPlayer < fRadiusAll)
	{ // めり込んでいた場合は押し戻す
		// プレイヤーへのベクトルを正規化する
		D3DXVec3Normalize(&vecToPlayer, &vecToPlayer);
		m_pPlayer->SetPosition(*pPosPlayer + vecToPlayer * (fRadiusAll - fLengthToPlayer));
		vecToPlayer = *pPosPlayer - pos;
		vecToPlayer.y = 0.0f;
	}

	// 各ベクトルを正規化する
	D3DXVec3Normalize(&vecToPlayer, &vecToPlayer);
	D3DXVec3Normalize(&vecMove, &vecMove);

	// 反射ベクトルを求める
	float fDot = D3DXVec3Dot(&vecMove, &vecToPlayer);
	if (fDot > 0.0f) fDot *= -1;		// 反射ベクトルが内側に向かう場合反転

	vecReflect = vecMove - (2 * vecToPlayer * fDot);

	Vector2 vecXZ = Vec3::ToVector2(vecReflect, Vec3::Axis::Y);
	m_pPlayer->AddForceUnreverse(Vec2::Direction(-vecXZ, VECTOR2_NULL), (std::max)(m_fPower * Vec2::Length(vecXZ), MIN_BOUNCE_POWER), BOUNCE_UNCLAMP_FRAME);
	m_pStage->SetInvalidFrame(BOUNCE_STAGE_STOP_FRAME);

	if (m_bContact == false)
	{ // 接触した瞬間のみ効果音を再生 (接触中に毎フレーム鳴り直すのを防ぐ)
		CServiceLocator::GetSound()->Play(CSound::LABEL::SE_BOUNCE);
		m_bContact = true;
	}

	// LCD画面上の座標を計算 (pos -> ScreenSize)
	Vector2 v = Vector2((pos.x + m_pStage->GetSize()->x * 0.5f) / m_pStage->GetSize()->x, (-pos.z + m_pStage->GetSize()->y * 0.5f) / m_pStage->GetSize()->y);
	Vector2 s = SCREEN_SIZE;

	// LCDのエフェクト作成
	auto pLcdEffect = CLcdScreenEffect::Create(Vector3(v.x * s.x, v.y * s.y, 0.0f), VECTOR2_ONE * 200.0f, 360, 0.5f);
	pLcdEffect->BindTexture(context.pTexture->Register("data/TEXTURE/effect/effect102.png"));
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CSpring::Draw(const ManagerContext::RenderContext &context)
{
	DWORD fillMode;		// 現在のフィルモード
	DWORD lighting;		// 現在のライティングフラグ

	if (m_nCounterSpawn < SPAWN_FRAME)
	{ // 出現中はワイヤーフレームで、ライティングをオフにする
		context.pDevice->GetRenderState(D3DRS_FILLMODE, &fillMode);
		context.pDevice->GetRenderState(D3DRS_LIGHTING, &lighting);
		context.pDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);
		context.pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
	}

	CObjectX::Draw(context);

	if (m_nCounterSpawn < SPAWN_FRAME)
	{ // レンダーステートを元に戻す
		context.pDevice->SetRenderState(D3DRS_LIGHTING, lighting);
		context.pDevice->SetRenderState(D3DRS_FILLMODE, fillMode);
	}
}

//==================================================================================
// --- 通知処理 ---
//==================================================================================
void CSpring::Notified(const CObject *pSender, std::string_view message, const std::any &args)
{ // ポインタがプレイヤーへのポインタでは無かったら、スキップ
	if (pSender != m_pPlayer) return;
	// 死亡メッセージでは無かったならスキップ
	else if (message != NOTIFY_WHEN_DEATH) return;

	m_pPlayer = nullptr;		// プレイヤーが死亡したため、ポインタをnullにする
}

//==================================================================================
// --- 消滅開始処理 ---
//==================================================================================
void CSpring::Despawn(void)
{
	m_bDespawn = true;
	m_nCounterSpawn = 0;
}

//==================================================================================
// --- 出現処理 ---
//==================================================================================
void CSpring::UpdateSpawn(void)
{
	if (m_nCounterSpawn == 0)
	{ // まだ生成していなければパーティクルを生成
		CServiceLocator::GetSound()->Play(CSound::LABEL::SE_SPAWN);

		CParticle::Setting setting = {};
		setting.pos = m_posSpawned;
		setting.move = PARTICLE_MOVE;
		setting.scale = PARTICLE_SCALE;
		setting.color = PARTICLE_COLOR;
		setting.nLife = PARTICLE_LIFE;
		setting.nNumEffectFrame = 3;
		setting.posVariation = PARTICLE_POS_VARIATION;
		setting.moveVariation = PARTICLE_MOVE_VARIATION;

		const Matrix *pMtxStage = FindAnyObjectByType<CStage>()->GetMatrix();
		CParticle *pParticle = CParticle::Create(setting);
		pParticle->BindTexture(CServiceLocator::GetTexture()->Register("data/TEXTURE/effect/effect200.png"));
		pParticle->SetParent(pMtxStage);
		pParticle = CParticle::Create(setting);
		pParticle->BindTexture(CServiceLocator::GetTexture()->Register("data/TEXTURE/effect/effect201.png"));
		pParticle->SetParent(pMtxStage);
	}

	Vector3 pos;
	float fTime = SPAWN_LERP_SPD * m_nCounterSpawn;
	D3DXVec3Lerp(&pos, &m_posSpawn, &m_posSpawned, fTime);
	SetPosition(pos);
	m_nCounterSpawn++;
}

//==================================================================================
// --- 消滅処理 ---
//==================================================================================
void CSpring::UpdateDespawn(void)
{
	if (m_nCounterSpawn == 0)
	{ // まだ生成していなければパーティクルを生成
		CParticle::Setting setting = {};
		setting.pos = m_posSpawned;
		setting.move = PARTICLE_MOVE;
		setting.scale = PARTICLE_SCALE;
		setting.color = PARTICLE_COLOR;
		setting.nLife = PARTICLE_LIFE;
		setting.nNumEffectFrame = 3;
		setting.posVariation = PARTICLE_POS_VARIATION;
		setting.moveVariation = PARTICLE_MOVE_VARIATION;

		const Matrix *pMtxStage = FindAnyObjectByType<CStage>()->GetMatrix();
		CParticle *pParticle = CParticle::Create(setting);
		pParticle->BindTexture(CServiceLocator::GetTexture()->Register("data/TEXTURE/effect/effect200.png"));
		pParticle->SetParent(pMtxStage);
		pParticle = CParticle::Create(setting);
		pParticle->BindTexture(CServiceLocator::GetTexture()->Register("data/TEXTURE/effect/effect201.png"));
		pParticle->SetParent(pMtxStage);
	}

	Vector3 pos;
	float fTime = SPAWN_LERP_SPD * m_nCounterSpawn;
	D3DXVec3Lerp(&pos, &m_posSpawned, &m_posSpawn, fTime);
	SetPosition(pos);

	m_nCounterSpawn++;
	if (m_nCounterSpawn >= SPAWN_FRAME)
	{ // プレイヤーを消す
		Uninit();
	}
}