//==================================================================================
// 
// アイテムクラスのソースファイル [item.cpp]
// Author : TENMA SAITO
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/item/item.h"
#include "game/player/player.h"
#include "game/stage/stage.h"
#include "game/item/itemIcon.h"
#include "object/2d/object2DLcd.h"
#include "math/vec3math.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "sound/sound.h"
#include "render/renderer.h"
#include "effect/particle.h"
#include "render/texture.h"
#include "object/shadowSt.h"
#include "effect/itemBiteEffect.h"
#include "effect/modelParticle.h"
#include "object/3d/meshRing.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view MODEL_PATHS[static_cast<UINT>(CItem::TYPE::MAX)] =		// 各アイテムのモデルパス
	{
		"",
		"data/MODEL/rice.x",
		"data/MODEL/humbarg.x",
		"data/MODEL/miso_soup.x",
	};
	// 食べている間のパーティクル
	const Vector3 EAT_PARTICLE_MOVE = VECTOR3_ONE * 0.1f;			// 移動量
	const Vector3 EAT_PARTICLE_MOVE_VARIATION = VECTOR3_ONE * 10.0f;	// 移動量のぶれ
	const Vector2 EAT_PARTICLE_SCALE = Vector2(50.0f, 50.0f);		// 大きさ
	const Color EAT_PARTICLE_COLOR = Color(1.0f, 1.0f, 0.7f, 0.5f);	// 色
	constexpr int EAT_PARTICLE_LIFE = 120;			// 体力
	constexpr int EAT_PARTICLE_NUM_PER_FRAME = 60;	// 1フレームの生成数

	// 食べ終わった時の演出
	constexpr float BITE_EFFECT_WIDTH = 160.0f;		// 噛みつきエフェクトの幅
	constexpr int BITE_EFFECT_TIME = 30;			// 噛みつきエフェクトの時間
	const Vector3 FOOD_PARTICLE_MOVE = Vector3(0.0f, 8.0f, 0.0f);				// 食べかすの移動量
	const Vector3 FOOD_PARTICLE_MOVE_VARIATION = Vector3(10.0f, 4.0f, 10.0f);	// 食べかすの移動量のぶれ
	constexpr int FOOD_PARTICLE_LIFE = 90;			// 食べかすの体力
	constexpr int FOOD_PARTICLE_NUM = 8;			// 食べかすの数
	constexpr float FOOD_PARTICLE_GRAVITY = 0.3f;	// 食べかすの重力
	constexpr float FOOD_PARTICLE_BOUNCE = 0.8f;	// 食べかすの反発係数

	// 影
	const Vector3 SHADOW_SCALE = Vector3(10.0f, 10.0f, 10.0f);	// 影の大きさ
	const Vector3 SHADOW_OFFSET = Vector3(0.0f, 50.0f, 0.0f);	// 影の位置のオフセット

	// 獲得範囲を示すリング
	constexpr float RING_RADIUS_INNER = 100.0f;		// リングの内径
	constexpr float RING_WIDTH = 50.0f;				// リングの幅
	constexpr int RING_NUM_BLOCK = 10;				// リングの分割数

	// 浮遊・回転の動き
	constexpr float ROTATE_SPEED = 0.01f;			// 1フレームの回転量
	constexpr float FLOAT_FREQUENCY = 3.0f;			// 上下に揺れる速さ (回転量に対する倍率)
	constexpr float FLOAT_AMPLITUDE = 0.5f;			// 上下に揺れる幅
}

//==================================================================================
// --- アイテムの生成処理 ---
//==================================================================================
CItem *CItem::Create(const Vector3 &pos,
	const float fRadius,
	const int nLife,
	const TYPE type)
{
	CItem *pItem = new CItem;		// 生成したオブジェクトへのポインタ
	if (pItem != nullptr)
	{ // 生成出来ていれば初期化
		pItem->Init(pos, fRadius, nLife, type);
	}

	return pItem;
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CItem::CItem(const int nPriority) : CObjectX(nPriority)
{ // タイプ指定
	SetType(CObject::TYPE::ITEM);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CItem::~CItem()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CItem::Init(const Vector3 &pos,
	const float fRadius,
	const int nLife,
	const TYPE type)
{ // モデル生成
	CObjectX::Init(MODEL_PATHS[static_cast<UINT>(type)], pos, VECTOR3_NULL);

	// 画面下に配置
	m_posSpawned = pos;
	m_posSpawn = m_posSpawned;
	m_posSpawn.y = m_posSpawned.y - GetRadius();
	SetPosition(m_posSpawn);

	m_fRadius = fRadius;		// 半径保存
	m_nLife = nLife;			// 体力保存
	m_type = type;				// タイプ保存
	m_fTime = 1.0f / 60.0f;		// 線形補間の速度設定

	// パーティクルを生成
	CParticle::Setting setting = {};
	setting.pos = m_posSpawned;
	setting.move = EAT_PARTICLE_MOVE;
	setting.scale = Vector2(50.0f, 50.0f);
	setting.color = Color(1.0f, 1.0f, 1.0f, 0.6f);
	setting.nLife = EAT_PARTICLE_LIFE;
	setting.nNumEffectFrame = 3;
	setting.posVariation = Vector3(100.0f, 0.0f, 100.0f);
	setting.moveVariation = EAT_PARTICLE_MOVE_VARIATION;
	setting.fRadiusDecrease = 0.0f;

	const Matrix *pMtxStage = FindAnyObjectByType<CStage>()->GetMatrix();
	CParticle *pParticle = CParticle::Create(setting);
	pParticle->BindTexture(CServiceLocator::GetTexture()->Register("data/TEXTURE/effect/effect200.png"));
	pParticle->SetParent(pMtxStage);
	pParticle = CParticle::Create(setting);
	pParticle->BindTexture(CServiceLocator::GetTexture()->Register("data/TEXTURE/effect/effect201.png"));
	pParticle->SetParent(pMtxStage);

	// 影生成
	m_pShadowSt = CShadowSt::Create(GetMatrix());
	m_pShadowSt->SetScale(SHADOW_SCALE);
	m_pShadowSt->SetOffset(SHADOW_OFFSET);

	// アプリアイコン作成
	CStage *pStage = CStage::Find();

	// LCD画面上の座標を計算 (pos -> ScreenSize)
	Vector2 v = Vector2((pos.x + pStage->GetSize()->x * 0.5f) / pStage->GetSize()->x, (-pos.z + pStage->GetSize()->y * 0.5f) / pStage->GetSize()->y);
	Vector2 s = SCREEN_SIZE;
	Vector3 posIcon = Vector3(v.x * s.x, v.y * s.y, 0.0f);

	// アイコン作成
	m_pIcon = CItemIcon::Create(posIcon, type);
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CItem::Uninit(void)
{ // 紐づけられたオブジェクトのインスタンス破棄
	SafeUninit(m_pShadowSt);
	SafeUninit(m_pRing);
	SafeUninit(m_pIcon);

	// 親クラスの終了
	CObjectX::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CItem::Update(const ManagerContext::RenderContext &context)
{ // 死んでいたら処理をスキップ
	if (IsDeath() == true) return;

	if (GetSpawnFrame() < 0)
	{ // 停止フレーム中は更新しない
		return;
	}

	if (m_pPlayer == nullptr)
	{ // プレイヤーへのポインタが未取得の場合、取得
		m_pPlayer = CPlayer::Find();
	}

	if (m_pPlayer == nullptr)
	{ // プレイヤーがnullの場合スキップ
		return;
	}

	if (GetSpawnFrame() < 60)
	{ // アイテムを下から出現させる
		Vector3 pos;
		float fTime = m_fTime * GetSpawnFrame();
		D3DXVec3Lerp(&pos, &m_posSpawn, &m_posSpawned, fTime);
		SetPosition(pos);
		m_pShadowSt->SetDisp(false);
	}
	else
	{ // アイテムを上下に揺らしつつ回転させる
		m_fRotate += ROTATE_SPEED;
		Vector3 pos = *GetPosition();
		Vector3 rot = *GetRotation();
		pos.y += sinf(m_fRotate * FLOAT_FREQUENCY) * FLOAT_AMPLITUDE;
		rot.y = m_fRotate;
		SetPosition(pos);
		SetRotation(rot);
		m_pShadowSt->SetDisp(true);
	}

	float fLength = FLT_MAX;
	fLength = Vec3::Length(*m_pPlayer->GetPosition(), *GetPosition());
	if (fLength <= m_fRadius + m_pPlayer->GetRadius())
	{ // 獲得半径内にいれば、獲得ゲージを減らすため体力減少
		m_nLife--;
	}

	if (m_nLife <= 0)
	{ // 体力が尽きたら取得時処理を呼び出して死亡
		const Vector3 vecOrigin = VECTOR3_NULL;		// ローカル座標の原点
		Vector3 posWorld = *D3DXVec3TransformCoord(&posWorld, &vecOrigin, GetMatrix());
		m_pPlayer->Eat();
		CItemBiteEffect::Create(*GetPosition(), BITE_EFFECT_WIDTH, BITE_EFFECT_TIME, GetParent(), context.pFocus);
		CServiceLocator::GetSound()->Play(CSound::LABEL::SE_BITE);

		CModelParticle::Setting setting = {};
		setting.pos = *GetPosition();
		setting.move = FOOD_PARTICLE_MOVE;
		setting.moveVariation = FOOD_PARTICLE_MOVE_VARIATION;
		setting.nLife = FOOD_PARTICLE_LIFE;
		setting.nNum = FOOD_PARTICLE_NUM;
		setting.fGravity = FOOD_PARTICLE_GRAVITY;
		setting.fBounce = FOOD_PARTICLE_BOUNCE;
#if defined(ENABLE_LOOP) || defined(ENABLE_ALL)
		setting.sModelPath = "data/MODEL/food_particle_";
		// 種類によってパスを変える
		switch (m_type)
		{
		case CItem::TYPE::RICE:
			setting.sModelPath += "rice.x";
			break;
		case CItem::TYPE::SIDE_DISH:
			setting.sModelPath += "humbarg.x";
			break;
		case CItem::TYPE::SOUP:
			setting.sModelPath += "miso_soup.x";
			break;
		default:
			break;
		}
#elif defined(ENABLE_ORDER)
		setting.sModelPath += "rice.x";
#endif

		// パーティクル生成
		CModelParticle::Create(setting);

		Uninit();
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CItem::Draw(const ManagerContext::RenderContext &context)
{ 
	Matrix mtxShadow;		// シャドウマトリックス
	DWORD fillMode;		// 現在のフィルモード
	DWORD lighting;		// 現在のライティングフラグ

	if (GetSpawnFrame() < 60)
	{ // 出現中はワイヤーフレームで、ライティングをオフにする
		context.pDevice->GetRenderState(D3DRS_FILLMODE, &fillMode);
		context.pDevice->GetRenderState(D3DRS_LIGHTING, &lighting);
		context.pDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);
		context.pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
	}

	// 描画
	CObjectX::Draw(context);

	if (GetSpawnFrame() < 60)
	{ // レンダーステートを元に戻す
		context.pDevice->SetRenderState(D3DRS_LIGHTING, lighting);
		context.pDevice->SetRenderState(D3DRS_FILLMODE, fillMode);
	}
}