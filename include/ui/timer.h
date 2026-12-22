//==================================================================================
// 
// タイマークラスのヘッダーファイル [timer.h]
// Author : TENMA SAITO
// Date   : 2026/5/20
// 
//==================================================================================
#ifndef _TIMER_H_
#define _TIMER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "object/base/object.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CNumber;	

//**********************************************************************************
// *** タイマークラス ***
//**********************************************************************************
class CTimer : public CObject
{
public:
	CTimer(const int nPriority = DEFAULT_TIMER_PRIORITY);
	~CTimer();

	static CTimer *Create(const Vector3 &pos,
		const Vector2 &size,
		const int nNumNumber,
		const int nIdxTexture);

	static CTimer *Create(const Vector3 &pos,
		const Vector2 &size,
		const int nNumNumber,
		const int nScore,
		const int nIdxTexture);

	HRESULT Init(const Vector3 &pos,
		const Vector2 &size,
		const int nNumNumber,
		const int nIdxTexture);
	HRESULT Init(const Vector3 &pos,
		const Vector2 &size,
		const int nNumNumber, 
		const int nScore,
		const int nIdxTexture);
	void Uninit(void);
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	static constexpr int GetDefaultPriority(void) { return DEFAULT_TIMER_PRIORITY; }	// 既定の優先順位を取得
	void SetUpdate(const bool bUpdate);
	bool GetUpdate(void) const;
	void SetTimer(const int nScore);
	void AddTimer(const int nValue);
	int GetTimer(void) const;
	void SetColor(const Color &col);
	const Vector3 *GetNumberPosition(const int nDigit) const;
	const Vector2 *GetNumberSize(const int nDigit) const;
	int GetNumberValue(const int nDigit) const;
	const Vector3 *GetPosition(void) const { return &m_pos; }
	const Vector2 *GetSize(void) const { return &m_size; }
	float GetNumberMargin(void) const;
	int GetNumDigit(void) const { return m_nNumTime; }
	int GetTextureIndex(void) const { return m_nIdxTexture; }

	static CTimer *Find(void);	// シーン上のインスタンスを検索

private:
	static constexpr int DEFAULT_TIMER_PRIORITY = DEFAULT_2DUI_PRIORITY;	// タイマーの基本優先順位

	static constexpr int MAX_TIMERNUM = 8;								// タイマーの最大桁数

	std::array<std::unique_ptr<CNumber>, MAX_TIMERNUM> m_apNumber;		// 数値表示オブジェクトへのポインタ
	Vector3 m_pos = VECTOR3_NULL;	// 位置 (左上)
	Vector2 m_size = VECTOR2_NULL;	// 全体のサイズ (余白は含まない)
	int m_nIdxTexture = -1;	// テクスチャインデックス
	int m_nNumTime = 0;		// タイマーの桁数
	int m_nTime = 0;		// 現在のタイマー
	bool m_bUpdate = true;		// タイマーの自動更新フラグ
};

#endif