//==================================================================================
// 
// コンベアルールのヘッダーファイル [conveyor.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _CONVEYOR_H_		// インクルードガード
#define _CONVEYOR_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/rule/gamerule.h"

//**********************************************************************************
// *** コンベアルールクラス ***
//**********************************************************************************
class CConveyor : public CGameRule
{
public:
	CConveyor();
	~CConveyor();

	HRESULT Init(CGame *pGame, const ManagerContext::SceneContext &sceneContext) override;
	void Uninit(CGame *pGame) override;
	void Update(CGame *pGame, const ManagerContext::SceneContext &sceneContext) override;
	void Draw(CGame *pGame, const ManagerContext::SceneContext &sceneContext) override;

private:
};
#endif