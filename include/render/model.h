//==================================================================================
// 
// モデルクラスのヘッダーファイル [model.h]
// Author : TENMA SAITO
// Date   : 2026/6/2
// 
//==================================================================================
#ifndef _MODEL_H_		// インクルードガード
#define _MODEL_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "object/base/transformable.h"

//**********************************************************************************
// *** モデルクラス ***
//**********************************************************************************
class CModel : public CTransformable
{
public:
	CModel();
	~CModel();

	static CModel *Create(const char *pXFileName,
		const Vector3 &pos,
		const Vector3 &rot);

	HRESULT Init(const char *pXFileName,
		const Vector3 &pos,
		const Vector3 &rot);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	const Matrix *GetMtxWorld(void) const { return GetTransformMatrix(); }	// ワールドマトリックス (親モデルを含む)
	std::string_view GetFileName(void) const { return m_sFileName; }

private:
	LPD3DXMESH m_pMesh = nullptr;		// メッシュ(頂点情報)へのポインタ
	LPD3DXBUFFER m_pBuffMat = nullptr;	// マテリアルへのポインタ
	std::string m_sFileName;			// ファイル名
	std::vector<int> m_vIdx;			// テクスチャインデックスの配列
	DWORD m_dwNumMat = 0U;				// マテリアルの数
};
#endif