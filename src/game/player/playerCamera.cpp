//==================================================================================
// 
// プレイヤーカメラクラスのソースファイル [playerCamera.cpp]
// Author : TENMA SAITO
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/player/playerCamera.h"
#include "game/player/player.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "input/input.h"
#include "debug/debugproc.h"
#include "math/vec2math.h"
#include "math/vec3math.h"
#include "util/util.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr float LENGTH_PLAYER = 500.0f;		// カメラとプレイヤーの距離
	constexpr float ROTATE_SPD = 0.04f;			// カメラの回転速度
	constexpr float POSITION_DEST_ACCELE = 0.95f;	// カメラの目標位置への移動速度
	constexpr float CAMERA_ROT_Z = -0.4f;		// カメラの見下ろし角度
}

//==================================================================================
// --- プレイヤーカメラ生成 (所有権は呼び出し側へ。シーンの CCameraHolder に渡すこと) ---
//==================================================================================
std::unique_ptr<CPlayerCamera> CPlayerCamera::Create(CPlayer *pPlayer)
{ // null参照防止
	if (pPlayer == nullptr) return nullptr;

	auto pPlayerCam = std::make_unique<CPlayerCamera>();		// 生成したカメラ

	// 初期化
	pPlayerCam->Init(pPlayer);

	return pPlayerCam;
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CPlayerCamera::CPlayerCamera()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CPlayerCamera::~CPlayerCamera()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
void CPlayerCamera::Init(CPlayer *pPlayer)
{ // 引数を保存
	m_pPlayer = pPlayer;

	Vector3 posV = *CCamera::GetPosV();		// 視点座標
	Vector3 posR = *CCamera::GetPosR();		// 注視点座標
	Vector3 rot = *CCamera::GetRotate();	// 角度

	// 角度を調整
	rot.z = CAMERA_ROT_Z;

	// プレイヤーの絶対座標を注視点に設定
	Vector3 posWorld;
	posR = *D3DXVec3TransformCoord(&posWorld, m_pPlayer->GetPosition(), m_pPlayer->GetMatrix());

	// 視点座標を注視点座標から求める
	posV.x = posR.x + (sinf(rot.z) * sinf(rot.y) * LENGTH_PLAYER);
	posV.y = posR.y + (cosf(rot.z) * LENGTH_PLAYER);
	posV.z = posR.z + (sinf(rot.z) * cosf(rot.y) * LENGTH_PLAYER);

	// 位置と角度を適用
	CCamera::Init(posV, posR);
	CCamera::SetRotate(rot);
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CPlayerCamera::Update(void)
{
	Vector3 posV = *CCamera::GetPosV();		// 視点座標
	Vector3 posR = *CCamera::GetPosR();		// 注視点座標
	Vector3 rot = *CCamera::GetRotate();	// 角度
	Vector3 vecU = *CCamera::GetVecU();		// 上方向ベクトル
	CInputKeyboard *pKeyboard = CServiceLocator::GetInputKeyboard();		// キーボードへのポインタ

	// プレイヤーへのポインタが存在するなら
	if (m_pPlayer != nullptr)
	{ // プレイヤーへ滑らかに追従するために、過去の位置と現在位置で補間
		const Vector3 vecOrigin = VECTOR3_NULL;		// ローカル座標の原点
		Vector3 posWorld = *D3DXVec3TransformCoord(&posWorld, &vecOrigin, m_pPlayer->GetMatrix());
		Vector3 posDiff = posWorld - posR;					// 現在位置と予定位置の差分
		posR = posR + (posDiff * POSITION_DEST_ACCELE);		// 次の注視点座標を計算
	}

	// 視点座標を注視点座標から求める
	posV.x = posR.x + (sinf(rot.z) * sinf(rot.y) * LENGTH_PLAYER);
	posV.y = posR.y + (cosf(rot.z) * LENGTH_PLAYER);
	posV.z = posR.z + (sinf(rot.z) * cosf(rot.y) * LENGTH_PLAYER);

	// 位置と角度を適用
	CCamera::SetPosV(posV);
	CCamera::SetPosR(posR);
	CCamera::SetRotate(Vec3::FixedRotation(rot));
	CCamera::SetVecU(Vec2::ToVector3(Vec2::Arc(1.0f, m_fPhi * QUARTER_PI)));

//#ifdef _DEBUG
	// プレイヤーの位置を表示
	CDebugProc *pProc = CServiceLocator::GetDebugProc();		// デバッグ表示へのポインタ
	pProc->ForcePrint("====== カメラ ======\n");
	pProc->ForcePrint("視点   ({:.2f}/{:.2f}/{:.2f}) [Q/E]\n", PRINT_VECTOR3(*GetPosV()));
	pProc->ForcePrint("注視点 ({:.2f}/{:.2f}/{:.2f})\n", PRINT_VECTOR3(*GetPosR()));
	pProc->ForcePrint("角度   ({:.2f}/{:.2f}/{:.2f})\n", PRINT_VECTOR3(*GetRotate()));
	pProc->ForcePrint("上方向 ({:.2f}/{:.2f}/{:.2f})\n\n", PRINT_VECTOR3(*GetVecU()));
//#endif
}

//==================================================================================
// --- 設置処理 ---
//==================================================================================
void CPlayerCamera::SetCamera(void)
{ // カメラの設置
	CCamera::SetCamera();
}