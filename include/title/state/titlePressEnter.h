//==================================================================================
// 
// タイトルの入力待ちステートのヘッダーファイル [titlePressEnter.h]
// Author : TENMA SAITO
// Date   : 2026/12/21
// 
//==================================================================================
#ifndef _TITLE_PRESS_ENTER_H_		// インクルードガード
#define _TITLE_PRESS_ENTER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "title/state/titleState.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CObject2DLcd;

//**********************************************************************************
// *** タイトルの入力待ち処理クラス ***
//**********************************************************************************
class CTitlePressEnter : public CTitleState
{
protected:
	void OnEnter(CTitle *pTitle) override;
	void OnUpdate(CTitle *pTitle) override;
	void OnExit(CTitle *pTitle) override;

private:
	void StartGame(void);

	CObject2DLcd *m_pPressEnter = nullptr;	// 点滅させる「PRESS ENTER」
	CObject2DLcd *m_pGameBg = nullptr;		// ゲーム遷移用背景
	float m_fBlinkCounter = 0.0f;			// 点滅用のカウンター
	float m_fGameBgAlpha = 0.0f;			// ゲーム遷移用背景のα値
	int m_nCountBlinkAfterEnter = 0;		// Enterを押した後の点滅回数
	bool m_bWasEnter = false;			// Enterが押されたか
};
#endif
