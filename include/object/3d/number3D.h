//==================================================================================
// 
// 数字の3D表示(ポリゴン)クラスのヘッダーファイル [number3D.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _NUMBER_3D_H_		// インクルードガード
#define _NUMBER_3D_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "object/base/transformable.h"

//**********************************************************************************
// *** 数値3D表示クラス ***
//**********************************************************************************
class CNumber3D : public CTransformable
{
public:
	CNumber3D();
	virtual ~CNumber3D();

	static CNumber3D *Create(const Vector3 &pos,
		const Vector2 &size,
		const int nValue);

	HRESULT Init(const Vector3 &pos,
		const Vector2 &size,
		const int nValue);
	virtual void Uninit(void);
	virtual void Update(void);
	virtual void Draw(void);
	void Draw(const Matrix &mtx);
	void SetSize(const Vector2 &size);
	const Vector2 &GetSize(void) const { return m_size; }
	void SetColor(const Color &col);
	void SetAlpha(const float fAlpha) { SetColor(Color(m_col.r, m_col.g, m_col.b, fAlpha)); }
	const Color &GetColor(void) const { return m_col; }
	void SetNumber(const int nNumber);
	int GetNumber(void) const { return m_nNumber; }
	void SetDisp(const bool bDisp) { m_bDisp = bDisp; }
	bool GetDisp(void) const { return m_bDisp; }
	void BindTexture(const int nIdxTexture) { m_nIdxTexture = nIdxTexture; }
	const Matrix *GetMatrix(void) const { return &m_mtxWorld; }		// 最後に描画したワールドマトリックス

private:
	LPDIRECT3DVERTEXBUFFER9 m_pVtxBuff = nullptr;			// 頂点バッファ
	Matrix m_mtxWorld;					// 最後に描画したワールドマトリックス
	Vector2 m_size = VECTOR2_NULL;		// オブジェクトのサイズ
	Color m_col = COLOR_NULL;	// 色
	int m_nNumber = 0;			// 値
	int m_nIdxTexture = -1;		// テクスチャインデックス
	bool m_bDisp = true;		// 描画フラグ
};
#endif
