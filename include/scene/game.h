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
#include "core/stateMachine.h"
#include "object/base/observer.h"
#include "game/rule/gamerule.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CGameSetting;
class CPlayer;
class CStage;
class CSpring;

//**********************************************************************************
// *** ゲームクラス ***
//**********************************************************************************
class CGame : public CSceneBase<CGame, CScene::MODE::GAME>, public IObserver
{
	friend CGameRule;			// ゲームルールがゲームの内部を参照できるように
	friend class CGameState;			// ゲームステートが参照できるように

public:
	// カメラの番号 (Startでの追加順)
	enum class CAMERA
	{
		FIELD = 0,	// フィールドカメラ
		PLAYER,		// プレイヤーカメラ
		INTRODUCE,	// ゲーム前のイントロ用カメラ
		MAX
	};

	CGame();
	~CGame();

	HRESULT Init(const ManagerContext::SceneContext &sceneContext) override;
	void Uninit(void) override;
	void Update(const ManagerContext::SceneContext &sceneContext) override;
	void Draw(const ManagerContext::SceneContext &sceneContext) override;
	void Notified(const CObject *pSender, std::string_view message, const std::any &args = {}) override;
	const CGameSetting *GetGameSetting(void) const { return m_pGameSetting.get(); }

private:
	class CDebugEntry;		// デバッグ処理クラス (定義はソースファイル)

	HRESULT Start(const ManagerContext::SceneContext &sceneContext);

	std::unique_ptr<CGameSetting> m_pGameSetting;	// ゲーム設定
	CStateMachine<CGame> m_stateMachine;		// ゲームの進行ステート
	std::unique_ptr<CDebugEntry> m_pDebugEntry;	// デバッグ処理
	CPlayer *m_pPlayer = nullptr;		// プレイヤー
	CStage *m_pStage = nullptr;			// ステージ
	std::vector<CSpring*> m_vpSpring;	// バネ
};
#endif