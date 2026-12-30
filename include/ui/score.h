//==================================================================================
// 
// スコアクラスのヘッダーファイル [score.h]
// Author : TENMA SAITO
// Date   : 2026/5/16
// 
//==================================================================================
#ifndef _SCORE_H_
#define _SCORE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "object/base/object.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CNumber;		// 数値表示クラス

//**********************************************************************************
// *** スコアクラス ***
//**********************************************************************************
class CScore : public CObject
{
public:
	CScore(const int nPriority = SCORE_PRIORITY);
	~CScore();

	static CScore *Create(const int nIdxTexture, const D3DXVECTOR3 &pos, const D3DXVECTOR2 &size, const int nNumNumber);
	static CScore *Create(const int nIdxTexture, const D3DXVECTOR3 &pos, const D3DXVECTOR2 &size, const int nNumNumber, const int nScore);

	HRESULT Init(const int nIdxTexture, const D3DXVECTOR3 &pos, const D3DXVECTOR2 &size, const int nNumNumber);
	HRESULT Init(const int nIdxTexture, const D3DXVECTOR3 &pos, const D3DXVECTOR2 &size, const int nNumNumber, const int nScore);
	void Uninit(void);
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	static constexpr int GetDefaultPriority(void) { return SCORE_PRIORITY; }	// 既定の優先順位を取得
	void SetScore(const int nScore);
	void AddScore(const int nValue);
	int GetScore(void) const;
	int GetTotalScore(void) const;		// 加算待ちの分も含めたスコアを取得
	void SetColor(const Color &col);
	const Vector3 *GetNumberPosition(const int nDigit) const;
	const Vector2 *GetNumberSize(const int nDigit) const;
	int GetNumberValue(const int nDigit) const;
	const Vector3 *GetPosition(void) const { return &m_pos; }
	const Vector2 *GetSize(void) const { return &m_size; }
	int GetNumDigit(void) const { return m_nNumScore; }
	int GetTextureIndex(void) const { return m_nIdxTexture; }

	static CScore *Find(void);	// シーン上のインスタンスを検索

private:
	static constexpr int SCORE_PRIORITY = DEFAULT_2DUI_PRIORITY;		// スコアの基本優先順位

	static constexpr int MAX_SCORENUM = 8;							// スコアの最大桁数

	CNumber *m_apNumber[MAX_SCORENUM] = {};			// 数値表示オブジェクトへのポインタ
	Vector3 m_pos = VECTOR3_NULL;	// 位置 (左上)
	Vector2 m_size = VECTOR2_NULL;	// 全体のサイズ
	int m_nIdxTexture = -1;	// テクスチャインデックス
	int m_nNumScore = 0;	// スコアの桁数
	int m_nScore = 0;		// 現在のスコア
	int m_nAdditionalScore = 0;		// 追加予定のスコア
};

#endif