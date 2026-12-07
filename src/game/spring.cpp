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
#include "input/input.h"
#include "game/player/player.h"
#include "game/stage/stage.h"
#include "render/camera.h"
#include "math/vec3math.h"
#include "math/vec2math.h"
#include "util/util.h"

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CSpring *CSpring::Create(const Vector3 &pos,
	const Vector3 &vec,
	const float fPower)
{
	return Util::Create<CSpring>(pos, vec, fPower);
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
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CSpring::Uninit(void)
{ // 親クラスの終了
	CObjectX::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CSpring::Update(const ManagerContext::RenderContext &context)
{
	if (m_pPlayer == nullptr)
	{ // null参照防止の為、ポインタを検索
		CPlayer *pPlayer = CPlayer::Find();
		if (pPlayer == nullptr) return;

		m_pPlayer = pPlayer;		// ポインタ保存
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
	if (fDot > 0.0f) fDot *= -1;		// 反射ベクトルが内側に向かう場合スキップ

	vecReflect = vecMove - (2 * vecToPlayer * fDot);

	Vector2 vecXZ = Vec3::ToVector2(vecReflect, Vec3::Axis::Y);
	m_pPlayer->AddForceUnreverse(Vec2::Direction(-vecXZ, VECTOR2_NULL), (std::max)(m_fPower * Vec2::Length(vecXZ), 0.1f), 5);
	m_pStage->SetInvalidFrame(5);

#ifdef _DEBUG
	CCamera *pFocus = context.pFocus;		// 現在のシーンのフォーカス中カメラ
	if (pFocus == nullptr) return;

	CInputMouse *pMouse = CServiceLocator::GetInputMouse();
	Vector3 ray = pFocus->GetRayToScreen(pMouse->GetPositionInClient());
	if (IsHitByRay(*pFocus->GetPosV(), ray, 10000.0f)
		&& fabsf(ray.y) > 0.0001f)
	{
		if (pMouse->GetPress(CInputMouse::KEY::LEFT))
		{
			float t = -pFocus->GetPosV()->y / ray.y;
			if (t > 0.0f)
			{ // マウスで移動
				Vector3 pos = VECTOR3_NULL;
				pos.x = pFocus->GetPosV()->x + t * ray.x;
				pos.z = pFocus->GetPosV()->z + t * ray.z;
				SetPosition(pos);
			}
		}
		else if (pMouse->GetPress(CInputMouse::KEY::RIGHT))
		{
			float fValue = static_cast<float>(pMouse->GetMove(CInputMouse::SLOPE::LR)) / 100.0f;
			Vector3 rot = *GetRotation();
			rot.y += fValue;
			SetRotation(rot);
			m_vec = Vec3::Direction(rot);
		}
	}
#endif
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CSpring::Draw(const ManagerContext::RenderContext &context)
{
	CObjectX::Draw(context);
}