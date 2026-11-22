//==================================================================================
//
// トランスフォームクラスのヘッダーファイル [transform.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _TRANSFORM_H_		// インクルードガード
#define _TRANSFORM_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"

//**********************************************************************************
// *** トランスフォームクラス ***
// 位置・角度・スケールは親から見たローカルの値。
// ワールドマトリックスは GetMatrix() で必要になったときに計算し、キャッシュする。
//**********************************************************************************
class CTransform
{
public:
	CTransform() = default;
	explicit CTransform(const Vector3 &pos);
	explicit CTransform(const Vector3 &pos, const Quaternion &rot);
	explicit CTransform(const Vector3 &pos, const Quaternion &rot, const Vector3 &scale);
	~CTransform();

	// 親子のポインタを持つのでコピー・ムーブは禁止
	CTransform(const CTransform &) = delete;
	CTransform &operator=(const CTransform &) = delete;
	CTransform(CTransform &&) = delete;
	CTransform &operator=(CTransform &&) = delete;

	// --- ローカルの値 ---
	void SetPosition(const Vector3 &pos) { m_pos = pos; SetDirty(); }
	const Vector3 *GetPosition(void) const { return &m_pos; }
	void SetRotation(const Quaternion &rot) { m_rot = rot; SetDirty(); }
	const Quaternion *GetRotation(void) const { return &m_rot; }
	void SetEuler(const Vector3 &euler);
	Vector3 GetEuler(void) const;
	void SetScale(const Vector3 &scale) { m_scale = scale; SetDirty(); }
	const Vector3 *GetScale(void) const { return &m_scale; }

	// --- ワールドの値 ---
	const Matrix *GetMatrix(void) const;
	Vector3 GetWorldPosition(void) const;
	Vector3 GetRight(void) const;		// ワールドでの右方向 (+X、正規化済み)
	Vector3 GetUp(void) const;			// ワールドでの上方向 (+Y、正規化済み)
	Vector3 GetForward(void) const;		// ワールドでの前方向 (+Z、正規化済み)

	// --- 相対的な操作 ---
	void Translate(const Vector3 &move) { SetPosition(m_pos + move); }	// ローカルの位置に足す
	void Rotate(const Vector3 &axis, float fAngle);						// 親の空間の軸で回す
	void RotateLocal(const Vector3 &axis, float fAngle);				// 自分の空間の軸で回す

	// --- 親子関係 ---
	void SetParent(CTransform *pParent);	// nullptr で親から外れる。ローカルの値はそのまま
	CTransform *GetParent(void) const { return m_pParent; }
	const Matrix *GetParentMatrix(void) const { return (m_pParent != nullptr) ? m_pParent->GetMatrix() : nullptr; }
	std::span<CTransform *const> GetChild(void) const { return m_vpChild; }

private:
	void SetDirty(void);					// 自分と子孫のキャッシュを無効にする
	bool IsDescendant(const CTransform *pTransform) const;	// 指定したものが自分の子孫か

	CTransform *m_pParent = nullptr;	// 親のトランスフォーム
	std::vector<CTransform *> m_vpChild;	// 子供のトランスフォーム配列
	Vector3 m_pos = VECTOR3_NULL;		// 位置
	Quaternion m_rot = QUAT_IDENTITY;	// 角度
	Vector3 m_scale = VECTOR3_ONE;		// スケール

	// キャッシュ (GetMatrix が const でも更新できるよう mutable)
	// 複数スレッドから同時に GetMatrix を呼ぶとデータ競合になる
	mutable Matrix m_mtxWorld = MTX_IDENTITY;	// ワールドマトリックス
	mutable bool m_bDirty = true;		// ダーティフラグ (true なら再計算が必要)
};
#endif
