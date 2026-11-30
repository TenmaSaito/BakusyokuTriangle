//==================================================================================
// 
// コンベアルールのヘッダーファイル [conveyer.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _CONVEYER_H_		// インクルードガード
#define _CONVEYER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/rule/gamerule.h"

//**********************************************************************************
// *** コンベアルールクラス ***
//**********************************************************************************
class CConveyer : public CGameRule
{
public:
	CConveyer();
	~CConveyer();

	HRESULT Init(CGame *pGame, const ManagerContext::SceneContext &sceneContext) override;
	void Uninit(CGame *pGame) override;
	void Update(CGame *pGame, const ManagerContext::SceneContext &sceneContext) override;
	void Draw(CGame *pGame, const ManagerContext::SceneContext &sceneContext) override;

private:
};
#endif