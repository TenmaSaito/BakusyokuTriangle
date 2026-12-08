//==================================================================================
// 
// Xファイル情報クラスのヘッダーファイル [xInfo.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _XINFO_H_		// インクルードガード
#define _XINFO_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CXFile;

//**********************************************************************************
// *** XFILE関連情報クラス ***
//**********************************************************************************
class CXInfo
{
public:
	// リソース管理を任せるためフレンド登録
	friend CXFile;

	CXInfo() = default;
	~CXInfo() = default;

	void DrawSubset(DWORD dwAttribId) { m_pMesh->DrawSubset(dwAttribId); }
	int GetMatrialNum(void) const { return m_dwNumMat; }
	const D3DMATERIAL9 *GetMaterial(DWORD dwAttribId) const { return &m_vMat[dwAttribId]; }
	int GetTextureIdx(DWORD dwAttribId) const { return m_vIdx[dwAttribId]; }
	std::string_view GetFilePath(void) const { return m_sFilePath; }
	const Vector3 *GetVtxMin(void) const { return &m_vtxMin; }
	const Vector3 *GetVtxMax(void) const { return &m_vtxMax; }
	bool IsHitByRay(const Vector3 &start,
		const Vector3 &vec,
		const float fLength,
		const Matrix *pMtxInv);
	bool IsValid(void) const { return m_pBuffMat != nullptr && m_pMesh != nullptr && !m_sFilePath.empty(); }

private:
	HRESULT Init(std::string_view path);
	void Uninit(void);

	LPD3DXMESH m_pMesh = nullptr;			// メッシュ(頂点情報)へのポインタ
	LPD3DXBUFFER m_pBuffMat = nullptr;		// マテリアルへのポインタ
	std::vector<D3DMATERIAL9> m_vMat;		// マテリアルの配列
	std::vector<int> m_vIdx;				// テクスチャインデックスの配列
	std::string m_sFilePath;				// Xファイルパス
	DWORD m_dwNumMat = 0U;					// マテリアルの数
	Vector3 m_vtxMin = VECTOR3_NULL;		// モデルの各最小頂点の位置
	Vector3	m_vtxMax = VECTOR3_NULL;		// モデルの各最大頂点の位置
};
#endif
