//==================================================================================
// 
// カーソルクラスのヘッダーファイル [cursor.h]
// Author : TENMA SAITO
// Date   : 2026/12/14
// 
//==================================================================================
#ifndef _CURSOR_H_		// インクルードガード
#define _CURSOR_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/2d/object2DLcd.h"
#include "object/base/observer.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CPlayer;
class CMealManager;
class CDashedLine;

//**********************************************************************************
// *** カーソルクラス ***
//**********************************************************************************
class CCursor : public CObject2DLcd, public IObserver
{
public:
	CCursor(const int nPriority = CObject2DLcd::GetDefaultPriority());
	~CCursor();

	static CCursor *Create(const CPlayer *pPlayer, 
		const CMealManager *pMealManager,
		const Vector2 &stageSize);

	HRESULT Init(const CPlayer *pPlayer, 
		const CMealManager *pMealManager,
		const Vector2 &stageSize);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	void Notified(const CObject *pSender, std::string_view message, const std::any &args) override;

private:
	const CPlayer *m_pPlayer = nullptr;				// プレイヤー
	const CMealManager *m_pMealManager = nullptr;	// 食べ物管理クラス
	CDashedLine *m_pDashedLine = nullptr;		// 破線
	Vector2 m_stageSize = VECTOR2_NULL;			// ステージのサイズ
	float m_fSin = 0.0f;		// sinf用変数
};
#endif
