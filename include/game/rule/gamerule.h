//==================================================================================
// 
// ゲームルールのヘッダーファイル [gamerule.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _GAMERULE_H_		// インクルードガード
#define _GAMERULE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
namespace ManagerContext
{
	struct SceneContext;
}
class CGame;

//**********************************************************************************
// *** ゲームルールクラス (基底) ***
//**********************************************************************************
class CGameRule
{
public:
	// ゲームルールの種類
	enum class RULE
	{
		NONE = 0,		// 無し
		CONVEYOR,		// ベルトコンベア式 (一つとるとアイテムが新しく補充される)
		POOL,			// プール式 (全てのアイテムが一括で出現)
		MAX
	};

	CGameRule();
	virtual ~CGameRule();

	static CGameRule *Create(CGame *pGame, 
		const RULE rule, 
		const ManagerContext::SceneContext &sceneContext);

	virtual HRESULT Init(CGame *pGame, const ManagerContext::SceneContext &sceneContext) = 0;
	virtual void Uninit(CGame *pGame) = 0;
	virtual void Update(CGame *pGame, const ManagerContext::SceneContext &sceneContext) = 0;
	virtual void Draw(CGame *pGame, const ManagerContext::SceneContext &sceneContext) = 0;
	RULE GetRule(void) const { return m_rule; }

private:
	RULE m_rule = RULE::NONE;		// ゲームルール
};
#endif