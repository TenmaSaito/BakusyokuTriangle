//==================================================================================
// 
// ゲームのインゲームステートのヘッダーファイル [gameInGame.h]
// Author : TENMA SAITO
// Date   : 2026/12/15
// 
//==================================================================================
#ifndef _GAME_IN_GAME_H_		// インクルードガード
#define _GAME_IN_GAME_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/state/gameState.h"
#include "game/rule/gamerule.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CTimer;
class CStagePolygon3DByLcd;

//**********************************************************************************
// *** ゲームのインゲーム処理クラス ***
//**********************************************************************************
class CGameInGame : public CGameState
{
protected:
	void OnEnter(CGame *pGame) override;
	void OnUpdate(CGame *pGame) override;
	void OnExit(CGame *pGame) override;

private:
	std::unique_ptr<CGameRule> m_pRule;		// ゲームルール
	CTimer *m_pTimer = nullptr;		// タイマー
	CStagePolygon3DByLcd *m_pKcalFloat = nullptr;	// 浮かび上がるkcal
};
#endif
