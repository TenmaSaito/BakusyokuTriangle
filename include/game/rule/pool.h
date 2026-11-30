//==================================================================================
// 
// プールルールのヘッダーファイル [pool.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _POOL_H_		// インクルードガード
#define _POOL_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/rule/gamerule.h"

//**********************************************************************************
// *** プールルールクラス ***
//**********************************************************************************
class CPool : public CGameRule
{
public:
	CPool();
	~CPool();

	HRESULT Init(CGame *pGame, const ManagerContext::SceneContext &sceneContext) override;
	void Uninit(CGame *pGame) override;
	void Update(CGame *pGame, const ManagerContext::SceneContext &sceneContext) override;
	void Draw(CGame *pGame, const ManagerContext::SceneContext &sceneContext) override;

private:
};
#endif