//==================================================================================
// 
// ライトクラスのヘッダーファイル [light.h]
// Author : TENMA SAITO
// Date   : 2026/5/8
// 
//==================================================================================
#ifndef _LIGHT_H_		// インクルードガード
#define _LIGHT_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"

//**********************************************************************************
// *** ライトクラス ***
//**********************************************************************************
class CLight
{
public:
	CLight();
	~CLight();

	void Init(void);
	void Uninit(void);
	void Update(void);
	const D3DLIGHT9 *GetLight(const int nIdx) const { return &m_aLight[nIdx]; }

private:
	class CDebugEntry;		// デバッグ処理クラス (定義はソースファイル)

	static constexpr int DEFAULT_LIGHT_NUM = 3;	// ライトの基本数

	D3DLIGHT9 m_aLight[DEFAULT_LIGHT_NUM] = {};		// ライトの情報
	Vector3 m_rot = VECTOR3_NULL;	// 角度
	int m_nIdxLight = -1;			// 現在操作しているライト
	std::unique_ptr<CDebugEntry> m_pDebugEntry;	// デバッグ処理
};
#endif