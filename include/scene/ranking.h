//==================================================================================
// 
// ランキングシーンのヘッダーファイル [ranking.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _RANKING_H_		// インクルードガード
#define _RANKING_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "scene/scene.h"
#include "core/stateMachine.h"
#include "network/protocol_ranking.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CRankingSetting;
class CRankingState;

//**********************************************************************************
// *** ランキングクラス ***
//**********************************************************************************
class CRanking : public CSceneBase<CRanking, CScene::MODE::RANKING>
{
	friend CRankingState;

public:
	CRanking();
	~CRanking();

	HRESULT Init(const ManagerContext::SceneContext &sceneContext) override;
	void Uninit(void) override;
	void Update(const ManagerContext::SceneContext &sceneContext) override;
	void Draw(const ManagerContext::SceneContext &sceneContext) override;
	const CRankingSetting *GetRankingSetting(void) const { return m_pRankingSetting.get(); }

private:
	void Start(const ManagerContext::SceneContext &sceneContext);
	void CreateRanking(const ManagerContext::SceneContext &sceneContext);

	std::unique_ptr<CRankingSetting> m_pRankingSetting;		// ランキング設定
	CStateMachine<CRanking> m_stateMachine;			// ランキングの進行ステート
	std::array<int, MAX_RANKING> m_aScore = {};		// 各順位のスコア
	int m_nRank = 0;		// ランキングの順位
	bool m_bConnecting = false;		// サーバーに接続中か
};
#endif