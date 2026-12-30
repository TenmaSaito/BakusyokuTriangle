//==================================================================================
// 
// プレイヤークラスのソースファイル [player.cpp]
// Author : TENMA SAITO
// Date   : 2026/9/28
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/player/player.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "render/renderer.h"
#include "input/inputKeyboard.h"
#include "input/joypad.h"
#include "render/light.h"
#include "debug/debugproc.h"
#include "debug/debug.h"
#include "math/vec2math.h"
#include "math/vec3math.h"
#include "math/matrix.h"
#include "util/util.h"
#include "render/texture.h"
#include "render/camera/camera.h"
#include "game/stage/stage.h"
#include "game/stage/wall.h"
#include "math/ray.h"
#include "object/3d/objectXAfterImage.h"
#include "object/3d/objectBillboard3D.h"
#include "game/player/speechBubble.h"
#include "object/shadowSt.h"
#include "lcd/lcdScreenEffect.h"
#include "lcd/lcdSpeechBubble.h"
#include "effect/particle.h"
#include "ui/pause.h"
#include "sound/sound.h"
#include <bitset>

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr int SPAWN_FRAME = 90;		// 出現演出の合計フレーム
	constexpr float SPAWN_LERP_SPD = 1.0f / SPAWN_FRAME;		// プレイヤー出現時の線形補間速度
	constexpr float RESIST_POW = 0.75f;				// 摩擦
	constexpr float ANGLE_DEST_ACCELE = 0.1f;		// 目標角度への移動速度
	constexpr float VALUE_ROT = 0.005f;				// 回転速度
	constexpr float MAX_ROT_VALUE = 0.5f;			// 最大回転速度
	constexpr float RESIST_ROT = 0.001f;			// 減速速度
	constexpr float SCALE_VALUE = 1.0f;				// 拡大倍率
	constexpr float RAY_LENGTH = 50.0f;				// レイの長さ
	constexpr float SCALING_SIN = PI;				// 拡縮の初期値
	constexpr float SCALING_SIN_DECREASE = 0.1f;	// 拡縮の減少速度
	const Vector3 VEC_QUAT = Vector3(1, 0, 0);		// 初期任意軸
	const Color VEC_PLAYER_RAY_COL = Color(0.0f, 1.0f, 0.0f, 1.0f);		// プレイヤーの向きのレイの色
	const Color VEC_QUAT_RAY_COL = Color(1.0f, 0.0f, 0.0f, 1.0f);		// 任意軸のレイの色

	// 出現時パーティクル
	const Vector3 PARTICLE_POS_VARIATION = Vector3(100.0f, 0.0f, 100.0f);	// 発生位置のぶれ
	const Vector3 PARTICLE_MOVE = VECTOR3_ONE * 0.1f;				// 移動量
	const Vector3 PARTICLE_MOVE_VARIATION = VECTOR3_ONE * 10.0f;	// 移動量のぶれ
	const Vector2 PARTICLE_SCALE = Vector2(50.0f, 50.0f);		// 大きさ
	const Color PARTICLE_COLOR = Color(1.0f, 1.0f, 0.7f, 0.5f);	// 色
	constexpr int PARTICLE_LIFE = 120;			// 体力
	constexpr int PARTICLE_NUM_PER_FRAME = 60;	// 1フレームの生成数

	constexpr float INSTANT_TURN_ANGLE = PI * 1.0f;	// これ以上向きが変わると即時に振り向く角度
	constexpr float INSTANT_DOWN_ANGLE = PI * 0.45f;		// これ以上向きが変わると速度が減速する角度
	constexpr int AFTERIMAGE_LIFE = 15;				// 残像の寿命
	constexpr float AFTERIMAGE_START_ALPHA = 0.5f;		// 残像の開始α値
	constexpr float EAT_SCALE_RATE = 1.01f;			// アイテムを食べた時の拡大率
	constexpr float EAT_ROT_SPEED_RATE = 0.99f;		// アイテムを食べた時の回転速度の倍率
	constexpr float GRAVITY = 0.25f;		// 重力
	const Vector3 BUBBLE_OFFSET = Vector3(100.0f, 0.0f, 100.0f);	// 吹き出しの位置のオフセット
	const Vector2 BUBBLE_SIZE = Vector2(150.0f, 185.0f);			// 吹き出しの大きさ
	const Vector3 SHADOW_SCALE = Vector3(3.0f, 50.0f, 3.0f);		// 影の大きさ

	// デバッグ用ステータス変更
	constexpr int DEBUG_REPEAT_WAIT = 5;			// リピート入力の待機時間
	constexpr int DEBUG_REPEAT_INTERVAL = 1;		// リピート入力の間隔
	constexpr float DEBUG_SCALE_STEP = 0.1f;		// 拡大倍率の変更量
	constexpr float DEBUG_ROT_SPEED_STEP = 0.005f;	// 回転速度の変更量
}

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CPlayer *CPlayer::Create(const std::string_view pFilename,
	const Vector3 &pos,
	const float fRadius)
{
	CPlayer *pPlayer = new CPlayer;		// 生成したオブジェクトへのポインタ
	if (pPlayer != nullptr)
	{ // 初期化処理
		pPlayer->Init(pFilename, pos, fRadius);
	}

	return pPlayer;
}

//==================================================================================
// --- 検索処理 ---
//==================================================================================
CPlayer *CPlayer::Find(void)
{
	return FindAnyObjectByType<CPlayer>(PLAYER_PRIORITY);
}

//**********************************************************************************
// *** プレイヤーのデバッグ処理クラス ***
//**********************************************************************************
class CPlayer::CDebugEntry : public IDebugEntry
{
public:
	explicit CDebugEntry(CPlayer &owner) : m_owner(owner) {}
	void Update(const ManagerContext::RenderContext &context) override;

private:
	CPlayer &m_owner;		// 所有者 (読み取り専用)
};

//==================================================================================
// --- デバッグ処理の更新 ---
//==================================================================================
void CPlayer::CDebugEntry::Update(const ManagerContext::RenderContext &)
{
	if (CManager::GetInstance()->GetEnablePause() == false)
	{ // ポーズ中はラインの寿命が減らず溜まり続けるため、描画しない
		// デバッグ用ライン表示
		CRay vecPlayer;		// プレイヤーの向き
		Vector2 vec = Vec2::Direction(Util::FixedRotation(-m_owner.GetRotation()->y));		// プレイヤーの向き
		Vector3 posCalc = *D3DXVec3TransformCoord(&posCalc, m_owner.GetPosition(), m_owner.GetParent());

		// プレイヤーの向きの情報を指定し描画
		vecPlayer.SetStart(posCalc);
		vecPlayer.SetVector(Vector3(vec.x, 0.0f, -vec.y));
		vecPlayer.SetLength(RAY_LENGTH + m_owner.GetRadius());
		vecPlayer.SetColor(VEC_PLAYER_RAY_COL);
		vecPlayer.Draw();

		// 任意軸の向きの情報を指定し描画
		vecPlayer.SetVector(m_owner.m_vecAxis);
		vecPlayer.SetColor(VEC_QUAT_RAY_COL);
		vecPlayer.Draw();

		// 任意軸の逆向きの情報を指定し描画
		vecPlayer.SetVector(-m_owner.m_vecAxis);
		vecPlayer.Draw();
	}

	CInputSystem *pSystem = CInputSystem::GetInstance();
	if(pSystem->GetKeyboard()->GetTrigger(DIK_E)) m_owner.Eat();

	// デバッグ情報表示
	CDebugProc *pProc = CServiceLocator::GetDebugProc();		// デバッグ表示へのポインタ
	pProc->Print("====== プレイヤー ======\n");
	pProc->Print("座標     ({:.2f}/{:.2f}/{:.2f})\n", PRINT_VECTOR3(*m_owner.GetPosition()));
	pProc->Print("角度     ({:.2f}/{:.2f}/{:.2f})\n", PRINT_VECTOR3(*m_owner.GetRotation()));
	pProc->Print("移動量   ({:.2f}/{:.2f}/{:.2f})\n", PRINT_VECTOR3(m_owner.m_move));
	pProc->Print("回転軸   ({:.2f}/{:.2f}/{:.2f})\n", PRINT_VECTOR3(m_owner.m_vecAxis));
	pProc->Print("回転量   ({:.4f})\n", m_owner.m_fValueRot);
	pProc->Print("回転速度 ({:.4f})\n", m_owner.m_fRotSpeed);
	pProc->Print("半径     ({:.4f}) [1/2]\n", m_owner.GetRadius());
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CPlayer::CPlayer(const int nPriority) : CObjectX(nPriority)
{ // タイプの設定
	SetType(TYPE::PLAYER);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CPlayer::~CPlayer()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CPlayer::Init(const std::string_view pFilename,
	const Vector3 &pos,
	const float fRadius)
{ // 親クラスの初期化
	CObjectX::Init(pFilename, pos, VECTOR3_NULL);

	// 画面下に配置
	m_posSpawned = pos;
	m_posSpawned.y = pos.y + GetRadius();
	m_posSpawn = m_posSpawned;
	m_posSpawn.y = m_posSpawned.y - CObjectX::GetRadius();
	SetPosition(m_posSpawn);

	// 各メンバ変数を初期化
	m_fRadius = fRadius;
	m_vecAxis = VEC_QUAT;
	m_fValueRot = 0.0f;
	m_fRotSpeed = VALUE_ROT;
	m_fScaling = SCALE_VALUE;
	Mtx::Identity(&m_mtxRot);

	// 影生成
	m_pShadowSt = CShadowSt::Create(GetMatrix());
	m_pShadowSt->SetScale(SHADOW_SCALE);

	// 吹き出し生成
	m_pSpeechBubble = CLcdSpeechBubble::Create(this, Vector3(0.0f, 75.0f, 0.0), Vector2(320.0f, 120.0f));
	m_pSpeechBubble->BindTexture(CServiceLocator::GetTexture()->Register("data/TEXTURE/tablet/speech_bubble.png"));

	// デバッグ処理の生成
	m_pDebugEntry = std::make_unique<CDebugEntry>(*this);
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CPlayer::Uninit(void)
{ 
	// デバッグ処理の破棄
	m_pDebugEntry.reset();

	// 各オブジェクト破棄
	SafeUninit(m_pShadowSt);
	SafeUninit(m_pSpeechBubble);

	// 親クラスの終了処理
	CObjectX::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CPlayer::Update(const ManagerContext::RenderContext &context)
{ 
	if (m_nFrameFreeze > 0)
	{ // フリーズ中は更新を一切行わない
		m_nFrameFreeze--;
		return;
	}
	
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

	if (m_pStage == nullptr)
	{ // ステージを取得していなかったら取得
		m_pStage = CStage::Find();

		// ステージの取得に失敗した場合はスキップ
		if (m_pStage == nullptr) return;
	}

	if (m_nFrameUnclamp > 0)
	{
		m_nFrameUnclamp--;
	}

	if (m_fValueRot > MAX_ROT_VALUE && m_nFrameUnclamp <= 0)
	{ // 最大速度を超えていたら、修正
		m_fValueRot = MAX_ROT_VALUE;
	}
	else if (m_fValueRot > 0.0f)
	{ // 動いていない時は回転角を減少
		m_fValueRot -= RESIST_ROT * (m_fValueRot + (1.0f - m_fValueRot));
		if (m_fValueRot < 0.0f)
		{ // 0.0f以下になった場合は、0.0fに戻す
			m_fValueRot = 0.0f;
		}
	}
	else if (m_fValueRot < 0.0f)
	{
		m_fValueRot += RESIST_ROT;
		if (m_fValueRot > 0.0f) m_fValueRot = 0.0f;
	}

	// 回転軸を求める
	m_vecAxis = Vec2::ToVector3(Vec2::Direction(Util::FixedRotation(GetRotation()->y - HALF_PI)));
	m_vecAxis.z = m_vecAxis.y;
	m_vecAxis.y = 0.0f;

	// 入力処理を適用する為、移動量を計算
	float fCircumference = 0.0f;		// 円周の長さ
	float fPower = 0.0f;				// 移動量
	fCircumference = DOUBLE_PI * GetRadius();				// 円周の長さを求める
	fPower = (m_fValueRot / DOUBLE_PI) * fCircumference;	// 移動量を求める

	// 移動量を適用する為、加速度を更新
	Vector2 move = Vec2::Direction(Util::FixedRotation(-GetRotation()->y)) * fPower;
	m_move.x = move.x;
	m_move.z = -move.y;

	m_move.y -= GRAVITY;

	// 加速度を適用し、位置を更新
	SetPosition(*GetPosition() + m_move);
	if (GetPosition()->y < GetRadius())
	{ // 埋まっている為、座標を修正
		SetPosition(Vector3(GetPosition()->x, GetRadius(), GetPosition()->z));
	}

	// ステージから境界線を計算し、移動を制限
	Vector4 boader;		// 境界線
	Vector3 pos = *GetPosition();		// 現在位置

	// 境界線を計算
	boader.x = m_pStage->GetPosition()->x + (m_pStage->GetSize()->x * 0.5f) - GetRadius();		// 右端
	boader.y = m_pStage->GetPosition()->y + (m_pStage->GetSize()->y * 0.5f) - GetRadius();		// 上端
	boader.z = m_pStage->GetPosition()->y - (m_pStage->GetSize()->y * 0.5f) + GetRadius();		// 下端
	boader.w = m_pStage->GetPosition()->x - (m_pStage->GetSize()->x * 0.5f) + GetRadius();		// 左端

	// X軸の判定
	if (pos.x > boader.x) { pos.x = boader.x; }
	else if (pos.x < boader.w) { pos.x = boader.w; }

	// Z軸の判定
	if (pos.z > boader.y) { pos.z = boader.y; }
	else if (pos.z < boader.z) { pos.z = boader.z; }

	// 強制後の位置を反映
	SetPosition(pos);
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CPlayer::Draw(const ManagerContext::RenderContext &context)
{ // 親クラスの描画処理
	LPDIRECT3DDEVICE9 pDevice = context.pDevice;		// デバイスへのポインタ
	Matrix *pMtx = GetMatrixPtr();		// マトリックスへのポインタ
	Matrix mtxWorld;		// ワールドマトリックス
	Matrix mtxShadow;		// シャドウマトリックス

	// マトリックスの初期化
	Mtx::Identity(&mtxWorld);

	// マトリックスのスケーリング
	Mtx::CalcScale(&mtxWorld, m_scl * (m_fScaling + (m_fScaling * sinf(m_fScalingSin))));
	if (m_fScalingSin > 0.0f)
	{ // 角度が0.0fより大きければ減少させる
		m_fScalingSin -= SCALING_SIN_DECREASE;
		if (m_fScalingSin < 0.0f) m_fScalingSin = 0.0f;
	}

	// 回転軸における指定の回転角からクォータニオンを作成
	D3DXQuaternionRotationAxis(&m_quat, &m_vecAxis, m_fValueRot);

	// クォータニオンから回転マトリックスを作成
	Mtx::CalcRotation(&m_mtxRot, m_quat);

	// 回転マトリックスを掛け合わせる
	D3DXMatrixMultiply(&mtxWorld, &mtxWorld, &m_mtxRot);

	// 移動マトリックスを計算
	Vector3 posCalc = *D3DXVec3TransformCoord(&posCalc, GetPosition(), GetParent());
	Mtx::CalcPosition(&mtxWorld, posCalc);

	// 法線ベクトルの再正規化を有効化
	pDevice->SetRenderState(D3DRS_NORMALIZENORMALS, TRUE);

	DWORD fillMode;		// 現在のフィルモード
	DWORD lighting;		// 現在のライティングフラグ

	if (m_nCounterSpawn < SPAWN_FRAME)
	{ // 出現中はワイヤーフレームで、ライティングをオフにする
		context.pDevice->GetRenderState(D3DRS_FILLMODE, &fillMode);
		context.pDevice->GetRenderState(D3DRS_LIGHTING, &lighting);
		context.pDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);
		context.pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
	}

	// 描画
	CObjectX::Draw(mtxWorld, context);

	if (m_nCounterSpawn < SPAWN_FRAME)
	{ // レンダーステートを元に戻す
		context.pDevice->SetRenderState(D3DRS_LIGHTING, lighting);
		context.pDevice->SetRenderState(D3DRS_FILLMODE, fillMode);
	}

	// 法線ベクトルの再正規化を無効化
	pDevice->SetRenderState(D3DRS_NORMALIZENORMALS, FALSE);
}

//==================================================================================
// --- 回転追加処理 ---
//==================================================================================
void CPlayer::AddForce(const float fRotDest, const float fValueRot)
{ // 回転角が負の値だとアサーション
	assert(fValueRot >= 0.0f);
	if (GetPosition()->y > GetRadius()) return;

	// 角度を保存
	m_rotDest.y = Util::FixedRotation(fRotDest);
	m_fAngle = m_rotDest.y;

	if (m_fValueRot <= FLT_MIN && m_fValueRot > -FLT_MIN)
	{ // 回転速度がとても小さい場合、角度を目標角度に強制
		SetRotation(Vector3(0.0f, Util::FixedRotation(m_rotDest.y), 0.0f));
	}

	m_fValueRot += fValueRot;		// 速度

	// 差分を求める
	float fValue = m_rotDest.y - GetRotation()->y;

	// 差分を正規化して、絶対値に変換
	fValue = fabsf(Util::FixedRotation(fValue));
	if (fValue >= INSTANT_TURN_ANGLE)
	{ // プレイヤーの向きが前回とINSTANT_TURN_ANGLE以上離れていたら、回転量をマイナスにし、角度即時適用
		m_fValueRot *= -1;

		// 角度更新
		SetRotation(Vector3(0.0f, m_rotDest.y, 0.0f));
	}
	else if (fValue >= INSTANT_DOWN_ANGLE)
	{ // 角度が約90度離れていた場合、減速
		m_fValueRot *= RESIST_POW;
		float fAngle = m_rotDest.y - GetRotation()->y;
		fAngle = Util::FixedRotation(fAngle);

		SetRotation(Vector3(0.0f, Util::FixedRotation(GetRotation()->y + (fAngle * ANGLE_DEST_ACCELE)), 0.0f));
	}
	else
	{ // 通常の角度更新
		float fAngle = m_rotDest.y - GetRotation()->y;
		fAngle = Util::FixedRotation(fAngle);

		SetRotation(Vector3(0.0f, Util::FixedRotation(GetRotation()->y + (fAngle * ANGLE_DEST_ACCELE)), 0.0f));
	}
}

//==================================================================================
// --- 上方向への力追加処理 ---
//==================================================================================
void CPlayer::AddForceUp(const float fValue)
{
	m_move.y = fValue;
}

//==================================================================================
// --- 回転追加処理 (角度の差による反転無し) ---
//==================================================================================
void CPlayer::AddForceUnreverse(const float fRotDest, const float fValueRot, const int nFrameUnclamp)
{// 回転角が負の値だとアサーション
	assert(fValueRot >= 0.0f);

	// 角度を保存
	m_rotDest.y = Util::FixedRotation(fRotDest);
	m_fAngle = m_rotDest.y;

	// 角度を目標角度に強制
	SetRotation(Vector3(0.0f, Util::FixedRotation(m_rotDest.y), 0.0f));
	
	m_fValueRot = fValueRot;
	m_nFrameUnclamp = nFrameUnclamp;
}

//==================================================================================
// --- アイテム取得による拡大処理 ---
//==================================================================================
void CPlayer::Eat(void)
{
	m_fScaling *= EAT_SCALE_RATE;			// 拡大
	m_fRotSpeed *= EAT_ROT_SPEED_RATE;		// 速度は少し落とす
	m_fScalingSin = SCALING_SIN;		// 一定時間の間スケールを上下させる
}

//==================================================================================
// --- 吹き出しの成功表示処理 ---
//==================================================================================
void CPlayer::SpeakSuccess(void)
{
	if (m_pSpeechBubble != nullptr) m_pSpeechBubble->Success();
}

//==================================================================================
// --- 吹き出しの失敗表示処理 ---
//==================================================================================
void CPlayer::SpeakFailed(void)
{
	if (m_pSpeechBubble != nullptr) m_pSpeechBubble->Failed();
}

//==================================================================================
// --- 更新一時停止処理 ---
//==================================================================================
void CPlayer::Freeze(const int nFrame)
{
	m_nFrameFreeze = nFrame;
}

//==================================================================================
// --- 消滅開始処理 ---
//==================================================================================
void CPlayer::Despawn(void)
{
	m_bDespawn = true; 
	m_nCounterSpawn = 0;
	m_posSpawned = *GetPosition();
}

//==================================================================================
// --- 出現処理 ---
//==================================================================================
void CPlayer::UpdateSpawn(void)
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
		m_pShadowSt->SetDisp(false);
	}

	Vector3 pos;
	float fTime = SPAWN_LERP_SPD * m_nCounterSpawn;
	D3DXVec3Lerp(&pos, &m_posSpawn, &m_posSpawned, fTime);
	SetPosition(pos);
	m_nCounterSpawn++;
	if (m_nCounterSpawn >= SPAWN_FRAME)
	{ // プレイヤーの影を出す
		m_pShadowSt->SetDisp(true);
	}
}

//==================================================================================
// --- 消滅処理 ---
//==================================================================================
void CPlayer::UpdateDespawn(void)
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

		const Matrix *pMtxStage = FindAnyObjectByType<CStage>()->GetMatrix();		// プレイヤーより長く残るため、親はステージにする
		CParticle *pParticle = CParticle::Create(setting);
		pParticle->BindTexture(CServiceLocator::GetTexture()->Register("data/TEXTURE/effect/effect200.png"));
		pParticle->SetParent(pMtxStage);
		pParticle = CParticle::Create(setting);
		pParticle->BindTexture(CServiceLocator::GetTexture()->Register("data/TEXTURE/effect/effect201.png"));
		pParticle->SetParent(pMtxStage);
		m_pShadowSt->SetDisp(false);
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