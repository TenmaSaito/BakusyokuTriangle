//==================================================================================
// 
// アイテム関連処理の管理クラスのヘッダーファイル [mealManager.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _MEAL_MANAGER_H_
#define _MEAL_MANAGER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/base/object.h"
#include "object/base/observer.h"
#include "game/rule/gamerule.h"
#include <map>

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CItemSpawner;
class CEatingRule;
class CEatingDirector;
class CItem;
class CPlayer;
class CStage;
class CCamera;
class CCameraHolder;

//**********************************************************************************
// *** アイテム関連処理の管理クラス ***
//**********************************************************************************
class CMealManager final : public CObject, public IObserver
{
public:
	CMealManager();
	~CMealManager();

	static CMealManager *Create(std::string_view sPath,
		CPlayer *pPlayer,
		CStage *pStage,
		const CGameRule::RULE rule,
		CCameraHolder *pCameras,
		CCamera *pCamPlayer,
		CCamera *pCamField);

	HRESULT Init(std::string_view sPath, 
		CPlayer *pPlayer,
		CStage *pStage,
		const CGameRule::RULE rule,
		CCameraHolder *pCameras,
		CCamera *pCamPlayer,
		CCamera *pCamField);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Notified(const CObject *pSender, std::string_view message, const std::any &args) override;
	int GetNextType(void) const;
	const std::vector<const CItem*> GetItems(void) const;
	static constexpr int GetDefaultPriority(void) { return MEAL_MANAGER_PRIORITY; }	// 既定の優先順位を取得

private:
	void SetupDirector(void);
	void SpawnItems(const int nNumItem);
	void DestroyAllItems(void);

	static constexpr int MEAL_MANAGER_PRIORITY = FIRST_PRIORITY;		// このクラスの優先順位
	std::unique_ptr<CItemSpawner> m_pItemSpawner;			// アイテムスポナー
	std::unique_ptr<CEatingRule> m_pEatingRule;				// 取得ルール
	std::unique_ptr<CEatingDirector> m_pEatingDirector;		// 演出管理
	std::vector<std::pair<int, CItem*>> m_vItems;			// 生成したアイテムとインデックス
	CPlayer *m_pPlayer = nullptr;		// プレイヤー
	CStage *m_pStage = nullptr;			// ステージ
	CCameraHolder *m_pCameras = nullptr;	// カメラの所有者 (演出用)
	CCamera *m_pCamPlayer = nullptr;		// プレイヤーカメラ (演出用)
	CCamera *m_pCamField = nullptr;		// フィールドカメラ (演出用)
};
#endif