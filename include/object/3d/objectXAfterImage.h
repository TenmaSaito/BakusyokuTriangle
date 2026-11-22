//==================================================================================
// 
// オブジェクトXの残像クラスのヘッダーファイル [objectXAfterImage.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _OBJECTX_AFTERIMAGE_H_		// インクルードガード
#define _OBJECTX_AFTERIMAGE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/base/object.h"
#include "math/transform.h"

//**********************************************************************************
// *** オブジェクトXの残像クラス ***
// 生成時のワールドマトリックスをそのまま描画する。親を設定した場合は、
// そのマトリックスを親から見たものとして扱う。
//**********************************************************************************
class CObjectXAfterImage : public CObject
{
public:
	CObjectXAfterImage(const int nPriority = DEFAULT_OBJX_AFTERIMAGE_PRIORITY);
	~CObjectXAfterImage();

	static CObjectXAfterImage *Create(std::string_view pFilename,
		const Matrix &mtxWorld,
		const int nLife,
		const float fStartAlpha);

	HRESULT Init(std::string_view pFilename,
		const Matrix &mtxWorld,
		const int nLife,
		const float fStartAlpha);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	void SetParent(CTransform *pParent) { m_parentLink.SetParent(pParent); }	// nullptr で親を外す
	CTransform *GetParent(void) const { return m_parentLink.GetParent(); }

private:
	static constexpr int DEFAULT_OBJX_AFTERIMAGE_PRIORITY = DEFAULT_OBJ_PRIORITY;		// objXの残像の基本優先順位

	CTransform m_parentLink;	// 親への接続用 (親が先に破棄されても自動で外れる)
	Matrix m_mtxWorld;			// ワールドマトリックス
	float m_fAlpha = 0.0f;		// α値
	float m_fDecrease = 0.0f;	// α値の一フレーム当たりの減少値
	int m_nLife = 0;			// 体力
	UINT m_uIdxXInfo = 0U;		// XFILE情報へのインデックス
};
#endif