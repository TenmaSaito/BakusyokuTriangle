//==================================================================================
// 
// オブジェクトXクラスのヘッダーファイル [objectX.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _OBJECTX_H_		// インクルードガード
#define _OBJECTX_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/base/object.h"
#include "object/base/transformable.h"

//**********************************************************************************
// *** オブジェクトXクラス ***
//**********************************************************************************
class CObjectX : public CObject, public CTransformable
{
public:
	CObjectX(const int nPriority = DEFAULT_OBJX_PRIORITY);
	~CObjectX();

	static CObjectX *Create(std::string_view pFilename,
		const Vector3 &pos = DEFAULT_OBJX_POS,
		const Vector3 &rot = DEFAULT_OBJX_ROT);

	HRESULT Init(std::string_view pFilename,
		const Vector3 &pos,
		const Vector3 &rot);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	void Draw(const Matrix &mtx, const ManagerContext::RenderContext &context);
	void DrawShadow(const Matrix &mtxShadow, const ManagerContext::RenderContext &context);
	void SetScale(const Vector3 &scale) { m_scale = scale; }		// ワールドマトリックスには含まれない (派生クラスが独自に使う)
	const Vector3 *GetScale(void) const { return &m_scale; }
	const Matrix *GetMatrix(void) const { return GetTransformMatrix(); }	// トランスフォームのワールドマトリックス (親を含む)
	const Matrix *GetDrawMatrix(void) const;		// 最後に描画したワールドマトリックス (Draw(mtx) で上書きされたものを含む)
	const Vector3 *GetVtxMin(void) const { return &m_vtxMin; }
	const Vector3 *GetVtxMax(void) const { return &m_vtxMax; }
	std::string_view GetFileName(void) const { return m_sFilename; }
	bool IsHitByRay(const Vector3 &start, const Vector3 &vec, const float fLength);

protected:
	static constexpr int DEFAULT_OBJX_PRIORITY = DEFAULT_OBJ_PRIORITY;		// objXの基本優先順位

private:
	static constexpr ConstVector3 DEFAULT_OBJX_POS = VECTOR3_NULL;			// objXの基本位置
	static constexpr ConstVector3 DEFAULT_OBJX_ROT = VECTOR3_NULL;			// objXの基本角度

	HRESULT	LoadXFile(std::string_view pFilename);

	LPD3DXMESH m_pMesh = nullptr;			// メッシュ(頂点情報)へのポインタ
	LPD3DXBUFFER m_pBuffMat = nullptr;		// マテリアルへのポインタ
	std::vector<int> m_vIdx;				// テクスチャインデックスの配列
	DWORD m_dwNumMat = 0U;					// マテリアルの数
	Vector3 m_vtxMin = VECTOR3_NULL;		// モデルの各最小頂点の位置
	Vector3	m_vtxMax = VECTOR3_NULL;		// モデルの各最大頂点の位置
	Matrix m_mtxDraw;						// 最後に描画したワールドマトリックス
	Vector3 m_scale = VECTOR3_NULL;			// スケーリング倍率
	std::string m_sFilename;				// ファイル名
	bool m_bDrawn = false;					// 一度でも描画したか (m_mtxDraw が有効か)
};
#endif