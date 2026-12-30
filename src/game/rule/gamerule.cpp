//==================================================================================
// 
// ゲームルールのソースファイル [gamerule.cpp]
// Author : TENMA SAITO
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/rule/gamerule.h"
#include "game/rule/conveyor.h"
#include "game/rule/pool.h"
#include "game/rule/tutorial.h"
#include "scene/game.h"

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CGameRule *CGameRule::Create(CGame *pGame, 
	const RULE rule)
{ // 無効なルール生成を防止
	if (pGame == nullptr || !(rule > RULE::NONE && rule < RULE::MAX)) return nullptr;

	CGameRule *pRule = nullptr;		// 生成したルール

	// ルール毎のインスタンスを生成
	switch (rule)
	{
	case RULE::CONVEYOR:	// ベルトコンベア式
		pRule = new CConveyor;
		break;

	case RULE::POOL:		// プール式
		pRule = new CPool;
		break;

	case RULE::TUTORIAL:	// チュートリアル用
		pRule = new CTutorial;
		break;

	default:
		assert("未実装のルールを生成しました。" == nullptr);
		break;
	}

	if (pRule == nullptr) return nullptr;

	pRule->m_rule = rule;		// ルールを設定 (Init内でも参照できるよう先に設定)

	if (FAILED(pRule->Init(pGame)))
	{ // 初期化に失敗した場合、nullを返す
		pRule->Uninit(pGame);
		delete pRule;
		return nullptr;
	}

	return pRule;
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CGameRule::CGameRule()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CGameRule::~CGameRule()
{
}