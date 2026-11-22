//==================================================================================
//
// トランスフォームクラス [transform.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "math/transform.h"

//==================================================================================
// --- コンストラクタ (位置) ---
//==================================================================================
CTransform::CTransform(const Vector3 &pos)
{ // メンバ変数の初期化
	m_pos = pos;
}

//==================================================================================
// --- コンストラクタ (位置・角度) ---
//==================================================================================
CTransform::CTransform(const Vector3 &pos, const Quaternion &rot)
{ // メンバ変数の初期化
	m_pos = pos;
	m_rot = rot;
}

//==================================================================================
// --- コンストラクタ (位置・角度・スケール) ---
//==================================================================================
CTransform::CTransform(const Vector3 &pos, const Quaternion &rot, const Vector3 &scale)
{ // メンバ変数の初期化
	m_pos = pos;
	m_rot = rot;
	m_scale = scale;
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CTransform::~CTransform()
{
	// 親から外れる
	SetParent(nullptr);

	for (CTransform *pChild : m_vpChild)
	{ // 子供を親なしにする (子供のローカルの値がそのままワールドの値になる)
		pChild->m_pParent = nullptr;
		pChild->SetDirty();
	}
	m_vpChild.clear();
}

//==================================================================================
// --- オイラー角で角度を設定 (x:ピッチ y:ヨー z:ロール) ---
//==================================================================================
void CTransform::SetEuler(const Vector3 &euler)
{
	D3DXQuaternionRotationYawPitchRoll(&m_rot, euler.y, euler.x, euler.z);
	SetDirty();
}

//==================================================================================
// --- 角度をオイラー角で取得 (x:ピッチ y:ヨー z:ロール) ---
//==================================================================================
Vector3 CTransform::GetEuler(void) const
{
	Matrix mtxRot;
	D3DXMatrixRotationQuaternion(&mtxRot, &m_rot);

	// D3DXMatrixRotationYawPitchRoll と同じ並び (ロール→ピッチ→ヨー) で分解する
	const float fSinPitch = std::clamp(-mtxRot._32, -1.0f, 1.0f);
	const float fPitch = asinf(fSinPitch);

	// ピッチが ±90度付近ならヨーとロールを分けられないので、ロールを0にする
	constexpr float GIMBAL_EPSILON = 0.9999f;
	if (fabsf(fSinPitch) > GIMBAL_EPSILON)
	{
		return Vector3(fPitch, atan2f(-mtxRot._13, mtxRot._11), 0.0f);
	}

	return Vector3(fPitch, atan2f(mtxRot._31, mtxRot._33), atan2f(mtxRot._12, mtxRot._22));
}

//==================================================================================
// --- ワールドマトリックスを取得 (必要なときだけ再計算) ---
//==================================================================================
const Matrix *CTransform::GetMatrix(void) const
{
	if (m_bDirty)
	{
		Matrix mtxRot;	// 回転マトリックス

		// 回転マトリックスを計算
		D3DXMatrixRotationQuaternion(&mtxRot, &m_rot);

		// マトリックス計算
		m_mtxWorld._11 = m_scale.x * mtxRot._11;
		m_mtxWorld._12 = m_scale.x * mtxRot._12;
		m_mtxWorld._13 = m_scale.x * mtxRot._13;

		m_mtxWorld._21 = m_scale.y * mtxRot._21;
		m_mtxWorld._22 = m_scale.y * mtxRot._22;
		m_mtxWorld._23 = m_scale.y * mtxRot._23;

		m_mtxWorld._31 = m_scale.z * mtxRot._31;
		m_mtxWorld._32 = m_scale.z * mtxRot._32;
		m_mtxWorld._33 = m_scale.z * mtxRot._33;

		m_mtxWorld._41 = m_pos.x;
		m_mtxWorld._42 = m_pos.y;
		m_mtxWorld._43 = m_pos.z;

		m_mtxWorld._14 = m_mtxWorld._24 = m_mtxWorld._34 = 0.0f;
		m_mtxWorld._44 = 1.0f;

		// 親がいれば親のワールドマトリックスを掛ける
		if (m_pParent != nullptr)
		{
			D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, m_pParent->GetMatrix());
		}

		m_bDirty = false;
	}

	return &m_mtxWorld;
}

//==================================================================================
// --- ワールドの位置を取得 ---
//==================================================================================
Vector3 CTransform::GetWorldPosition(void) const
{
	const Matrix *pMtx = GetMatrix();
	return Vector3(pMtx->_41, pMtx->_42, pMtx->_43);
}

//==================================================================================
// --- ワールドの右方向を取得 ---
//==================================================================================
Vector3 CTransform::GetRight(void) const
{
	const Matrix *pMtx = GetMatrix();
	Vector3 vec(pMtx->_11, pMtx->_12, pMtx->_13);
	return *D3DXVec3Normalize(&vec, &vec);
}

//==================================================================================
// --- ワールドの上方向を取得 ---
//==================================================================================
Vector3 CTransform::GetUp(void) const
{
	const Matrix *pMtx = GetMatrix();
	Vector3 vec(pMtx->_21, pMtx->_22, pMtx->_23);
	return *D3DXVec3Normalize(&vec, &vec);
}

//==================================================================================
// --- ワールドの前方向を取得 ---
//==================================================================================
Vector3 CTransform::GetForward(void) const
{
	const Matrix *pMtx = GetMatrix();
	Vector3 vec(pMtx->_31, pMtx->_32, pMtx->_33);
	return *D3DXVec3Normalize(&vec, &vec);
}

//==================================================================================
// --- 親の空間の軸で回す ---
//==================================================================================
void CTransform::Rotate(const Vector3 &axis, float fAngle)
{
	Quaternion quat;
	D3DXQuaternionRotationAxis(&quat, &axis, fAngle);

	// D3DX は quat1 * quat2 で「quat1 の後に quat2」なので、後ろから掛ける
	m_rot *= quat;
	D3DXQuaternionNormalize(&m_rot, &m_rot);
	SetDirty();
}

//==================================================================================
// --- 自分の空間の軸で回す ---
//==================================================================================
void CTransform::RotateLocal(const Vector3 &axis, float fAngle)
{
	Quaternion quat;
	D3DXQuaternionRotationAxis(&quat, &axis, fAngle);

	// 今の向きより先に回すので、前から掛ける
	m_rot = quat * m_rot;
	D3DXQuaternionNormalize(&m_rot, &m_rot);
	SetDirty();
}

//==================================================================================
// --- 親を設定 ---
//==================================================================================
void CTransform::SetParent(CTransform *pParent)
{
	if (pParent == m_pParent) return;

	// 自分や自分の子孫を親にすると循環するので禁止
	assert(pParent != this && !IsDescendant(pParent) && "CTransform::SetParent : 親子関係が循環します");
	if (pParent == this || IsDescendant(pParent)) return;

	// 今の親の子供リストから外す
	if (m_pParent != nullptr)
	{
		std::erase(m_pParent->m_vpChild, this);
	}

	// 新しい親の子供リストに入れる
	m_pParent = pParent;
	if (m_pParent != nullptr)
	{
		m_pParent->m_vpChild.push_back(this);
	}

	SetDirty();
}

//==================================================================================
// --- 自分と子孫のキャッシュを無効にする ---
//==================================================================================
void CTransform::SetDirty(void)
{
	// 既に無効なら子孫も無効になっているので辿らない
	if (m_bDirty) return;

	m_bDirty = true;
	for (CTransform *pChild : m_vpChild)
	{
		pChild->SetDirty();
	}
}

//==================================================================================
// --- 指定したものが自分の子孫か ---
//==================================================================================
bool CTransform::IsDescendant(const CTransform *pTransform) const
{
	for (const CTransform *pCur = pTransform; pCur != nullptr; pCur = pCur->m_pParent)
	{
		if (pCur->m_pParent == this) return true;
	}
	return false;
}
