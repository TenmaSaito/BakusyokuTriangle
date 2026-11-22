//==================================================================================
// 
// メッシュリングクラスのヘッダーファイル [meshRing.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _MESH_RING_H_
#define _MESH_RING_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/base/object.h"
#include "core/resourceable.h"
#include "object/base/transformable.h"

//**********************************************************************************
// *** メッシュリングクラス ***
//**********************************************************************************
class CMeshRing : public CObject, public CTransformable
{
public:
	CMeshRing(const int nPriority = MESH_RING_PRIORITY);
	~CMeshRing();

	static CMeshRing *Create(const Vector3 &pos,
		const Vector3 &rot,
		const float fRadiusInner,
		const float fRingWidth,
		const int nNumBlockRing,
		const ManagerContext::RenderContext &context);

	HRESULT Init(const Vector3 &pos, 
		const Vector3 &rot,
		const float fRadiusInner,
		const float fRingWidth,
		const int nNumBlockRing,
		const ManagerContext::RenderContext &context);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	void BindTexture(const int nIdxTexture) { m_nIdxTexture = nIdxTexture; }

protected:
	void SetRadiusInner(const float fRadiusInner);
	void SetRingWidth(const float fRingWidth);

private:
	HRESULT CreateVertex(const LPDIRECT3DDEVICE9 pDevice);
	HRESULT CreateIndex(const LPDIRECT3DDEVICE9 pDevice);
	void UpdateVertexPosition(void);

	static constexpr int MESH_RING_PRIORITY = DEFAULT_OBJ_PRIORITY;		// メッシュリングの優先順位
	int m_nIdxTexture = IResourceable::INVALID_RESOURCE_ID;		// テクスチャインデックス
	LPDIRECT3DVERTEXBUFFER9 m_pVtxBuff = nullptr;	// 頂点バッファ
	LPDIRECT3DINDEXBUFFER9 m_pIdxBuff = nullptr;	// インデックスバッファ
	float m_fRadiusInner = 0.0f;		// 内径
	float m_fRingWidth = 0.0f;			// リングの幅
	int m_nNumBlockRing = 0;		// リングの分割数
};
#endif