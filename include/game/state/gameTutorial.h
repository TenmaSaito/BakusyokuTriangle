//==================================================================================
// 
// ゲームのチュートリアルステートのヘッダーファイル [gameTutorial.h]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
#ifndef _GAME_TUTORIAL_H_		// インクルードガード
#define _GAME_TUTORIAL_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/state/gameState.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CStage;
class CObject2DLcd;
class CStagePolygon3DByLcd;
class CMealManager;
class CCursor;

//**********************************************************************************
// *** ゲームのチュートリアル処理クラス ***
//**********************************************************************************
class CGameTutorial : public CGameState
{
public:
	// チュートリアルフェーズ
	enum class PHASE
	{
		MOVE = 0,	// 動きかた
		ITEM,		// アイテムの取得
		NEXT,		// 次へ
		MAX
	};
	
protected:
	void OnEnter(CGame *pGame) override;
	void OnUpdate(CGame *pGame) override;
	void OnExit(CGame *pGame) override;

private:
	void OnMove(CGame *pGame);
	void OnItem(CGame *pGame);
	void OnNext(CGame *pGame);
	void OnClear(CGame *pGame);

	PHASE m_phase = PHASE::MAX;		// チュートリアルフェーズ
	CStage *m_pStage = nullptr;		// ステージ
	CStagePolygon3DByLcd *m_pTutorialInfo = nullptr;		// チュートリアルポリゴン
	CObject2DLcd *m_pInfoShadow = nullptr;		// チュートリアルポリゴンの影
	CMealManager *m_pMealManager = nullptr;		// チュートリアル用の食べ物管理
	CCursor *m_pCursor = nullptr;		// プレイヤーのチュートリアル用カーソル
	int m_nFrameLean = 0;		// 傾けたフレーム数
	int m_nFrameSuccess = 0;	// チュートリアルクリア演出の表示フレーム数
	int m_nItemType = 0;		// 現在のアイテムタイプ
	int m_nCntChangeItemType = 0;	// アイテムタイプが変わった回数
	int m_nCounterFrame = 0;		// フレームカウント
	bool m_bGameStart = false;		// ゲーム開始フラグ
};
#endif