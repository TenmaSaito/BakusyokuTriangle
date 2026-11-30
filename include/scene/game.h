//==================================================================================
// 
// ゲームシーンのヘッダーファイル [game.h]
// Author : TENMA SAITO
// Date   : 2026/9/28
// 
//==================================================================================
#ifndef _GAME_H_		// インクルードガード
#define _GAME_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "scene/scene.h"
#include "game/rule/gamerule.h"

//**********************************************************************************
// *** タイトルクラス ***
//**********************************************************************************
class CGame : public CSceneBase<CGame, CScene::MODE::GAME>
{
	friend CGameRule;		// ゲームルールがゲームの内部を参照できるように

public:
	CGame();
	~CGame();

	HRESULT Init(const ManagerContext::SceneContext &sceneContext) override;
	void Uninit(void) override;
	void Update(const ManagerContext::SceneContext &sceneContext) override;
	void Draw(const ManagerContext::SceneContext &sceneContext) override;

private:
	void Start(const ManagerContext::SceneContext &sceneContext);

	std::unique_ptr<CGameRule> m_pRule;		// ゲームルール
};

//**********************************************************************************
// *** ゲームシーンの設定クラス ***
//**********************************************************************************
class CGameSetting : public CSceneSettingBase<CGame>
{
public:
	CGameRule::RULE rule = CGameRule::RULE::CONVEYER;		// 使用するゲームルール
};
#endif