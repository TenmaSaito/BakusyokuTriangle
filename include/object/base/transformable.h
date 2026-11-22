//==================================================================================
//
// トランスフォームを持つオブジェクトの基底クラスのヘッダーファイル [transformable.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _TRANSFORMABLE_H_		// インクルードガード
#define _TRANSFORMABLE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "math/transform.h"

//**********************************************************************************
// *** トランスフォームを持つオブジェクトの基底クラス ***
// 位置・角度・親子関係を CTransform で管理する。
// 角度はオイラー角でも保持する (毎フレーム読み書きする処理でクォータニオンとの
// 往復変換による値の変化を防ぐため)。GetTransform() から直接回転させた場合、
// GetRotation() の値は更新されないので注意。
//**********************************************************************************
class CTransformable
{
public:
	// --- ローカルの値 ---
	void SetPosition(const Vector3 &position) { m_transform.SetPosition(position); }
	const Vector3 *GetPosition(void) const { return m_transform.GetPosition(); }
	void SetRotation(const Vector3 &rotation) { m_rot = rotation; m_transform.SetEuler(rotation); }
	const Vector3 *GetRotation(void) const { return &m_rot; }

	// --- ワールドの値 ---
	Vector3 GetWorldPosition(void) const { return m_transform.GetWorldPosition(); }

	// --- 親子関係 ---
	void SetParent(CTransform *pParent) { m_transform.SetParent(pParent); }		// nullptr で親を外す
	CTransform *GetParent(void) const { return m_transform.GetParent(); }

	// --- トランスフォーム本体 ---
	CTransform *GetTransform(void) { return &m_transform; }
	const CTransform *GetTransform(void) const { return &m_transform; }

protected:
	CTransformable() = default;
	~CTransformable() = default;

	// トランスフォームのワールドマトリックス (親を含む)
	const Matrix *GetTransformMatrix(void) const { return m_transform.GetMatrix(); }

private:
	CTransform m_transform;				// 位置・角度・親子関係
	Vector3 m_rot = VECTOR3_NULL;		// 角度 (オイラー角)
};
#endif
