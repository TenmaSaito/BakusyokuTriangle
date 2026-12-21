//==================================================================================
// 
// LCD用本クラスのヘッダーファイル [book.h]
// Author : TENMA SAITO
// Date   : 2026/12/15
// 
//==================================================================================
#ifndef _BOOK_H_		// インクルードガード
#define _BOOK_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/2d/object2DLcd.h"

//**********************************************************************************
// *** LCD用本クラス ***
//**********************************************************************************
class CBook : public CObject2DLcd
{
public:
	// 本の状態列挙
	enum class STATE
	{
		NONE = 0,	// 何もなし
		OPEN,	// 開いている最中
		STAY,	// 待機(透明)
		CLOSE,	// 閉じている最中
		MAX
	};

	CBook(const int nPriority = CObject2DLcd::GetDefaultPriority());
	~CBook();

	static CBook *Create(const Vector3 &pos, const Vector2 &size);

	HRESULT Init(const Vector3 &pos, const Vector2 &size);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	void Open(void);
	void Close(void);
	STATE GetState(void) const { return m_state; }
	static CBook *Find(void);

private:
	STATE m_state = STATE::NONE;	// 状態
	int m_nParttenAnim = 0;		// アニメーションNo
	int m_nStartFrame = 0;		// アニメーションの開始フレーム
	int m_nCounterState = 0;	// 状態カウント
};
#endif
