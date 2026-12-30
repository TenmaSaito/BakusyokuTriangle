//==================================================================================
//
// アイテム関連処理の管理クラスのソースファイル [mealManager.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/item/mealManager.h"
#include "game/item/itemSpawner.h"
#include "game/item/poolEatingRule.h"
#include "game/item/tutorialEatingRule.h"
#include "game/item/conveyorEatingRule.h"
#include "game/item/eatingDirector.h"
#include "game/item/itemLoader.h"
#include "game/item/item.h"
#include "game/player/player.h"
#include "game/stage/stage.h"
#include "render/camera/camera.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "ui/score.h"
#include "effect/screenEffect.h"
#include "util/util.h"

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CMealManager *CMealManager::Create(std::string_view sPath,
	CPlayer *pPlayer,
	CStage *pStage,
	const CGameRule::RULE rule,
	CCameraHolder *pCameras,
	CCamera *pCamPlayer,
	CCamera *pCamField)
{
	return Util::Create<CMealManager>(sPath, pPlayer, pStage, rule, pCameras, pCamPlayer, pCamField);
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CMealManager::CMealManager() : CObject(MEAL_MANAGER_PRIORITY)
{ // タイプ指定
	SetType(TYPE::ITEM_MANAGER);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CMealManager::~CMealManager()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CMealManager::Init(std::string_view sPath,
	CPlayer *pPlayer,
	CStage *pStage,
	const CGameRule::RULE rule,
	CCameraHolder *pCameras,
	CCamera *pCamPlayer,
	CCamera *pCamField)
{ // null参照防止
	if (pPlayer == nullptr || pStage == nullptr) return E_POINTER;

	// 引数代入
	m_pPlayer = pPlayer;
	m_pStage = pStage;
	m_pCameras = pCameras;
	m_pCamPlayer = pCamPlayer;
	m_pCamField = pCamField;

	// 各アイテム処理インスタンスを生成
	m_pItemSpawner = std::make_unique<CItemSpawner>();
	m_pEatingDirector = std::make_unique<CEatingDirector>();

	// ゲームのルール次第で取得ルールも変更
	if (rule == CGameRule::RULE::CONVEYOR)
	{ // ベルトコンベア式の場合
		m_pEatingRule = std::make_unique<CConveyorEatingRule>();
	}
	else if (rule == CGameRule::RULE::POOL)
	{ // プール式の場合
		m_pEatingRule = std::make_unique<CPoolEatingRule>();
	}
	else if (rule == CGameRule::RULE::TUTORIAL)
	{ // チュートリアル用の場合
		m_pEatingRule = std::make_unique<CTutorialEatingRule>();
	}

	// スクリプトを読み込み、スポナーとルールに反映
	CItemLoader loader;
	loader.BindItemSpawner(m_pItemSpawner.get());
	loader.BindEatingRule(m_pEatingRule.get());
	if (FAILED(loader.Load(sPath))) return E_FAIL;

	// ディレクターを設定
	SetupDirector();

	// 最初のウェーブのアイテムを生成
	SpawnItems(m_pEatingRule->GetSpawnItem());

	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CMealManager::Uninit(void)
{ // 残っているアイテムから監視を解除し終了 (解放後に通知が来るのを防ぐ)
	for (auto &items : m_vItems)
	{
		items.second->RemoveObserver(this);
		items.second->Uninit();
	}
	m_vItems.clear();

	// 親クラスの解放
	CObject::Release();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CMealManager::Update(const ManagerContext::RenderContext &context)
{ // 生成要求が無い場合スキップ
	if (m_pEatingRule->IsSpawnFlag() == false) return;

	// ルールが要求した数のアイテムを生成
	m_pEatingRule->ResetSpawnFlag();
	SpawnItems(m_pEatingRule->GetSpawnItem());
}

//==================================================================================
// --- 通知処理 ---
//==================================================================================
void CMealManager::Notified(const CObject *pSender,
	std::string_view message,
	const std::any &args)
{ // アイテムの死亡通知以外はスキップ
	if (pSender->GetType() != TYPE::ITEM) return;
	if (message != NOTIFY_WHEN_DEATH) return;

	const CItem *pItem = static_cast<const CItem *>(pSender);		// アイテムへキャスト

	// 管理配列から削除
	std::erase_if(m_vItems, [&pItem](const auto &items) { return pItem == items.second; });

	// 取得結果を判定し、演出担当に渡す
	const CEatingRule::EAT_RESULT result = m_pEatingRule->OnEat(pItem->GetItemType());
	m_pEatingDirector->Play(result,
		m_pEatingRule->GetCurrentScore());

	if (result == CEatingRule::EAT_RESULT::WRONG)
	{ // 誤食時、残りのアイテムを全て消す (再生成はルールのスポーンフラグに従う)
		DestroyAllItems();
	}
}

//==================================================================================
// --- 次に取得するべきアイテムのタイプ取得処理 ---
//==================================================================================
int CMealManager::GetNextType(void) const
{
	return static_cast<int>(m_pEatingRule->GetNext());
}

//==================================================================================
// --- 現存するアイテムの取得処理 ---
//==================================================================================
const std::vector<const CItem*> CMealManager::GetItems(void) const
{
	std::vector<const CItem*> ret;

	// 配列事前確保
	ret.reserve(m_vItems.size());
	for (const auto &items : m_vItems)
	{ // アイテムのポインタのみ抜き出し
		ret.push_back(items.second);
	}
	return ret;
}

//==================================================================================
// --- 残りのアイテムの全破棄処理 ---
//==================================================================================
void CMealManager::DestroyAllItems(void)
{
	for (auto &items : m_vItems)
	{ // 監視を解除してから破棄 (取得扱いの通知が来ないようにする)
		items.second->RemoveObserver(this);
		items.second->Uninit();
	}
	m_vItems.clear();
}

//==================================================================================
// --- アイテムの演出クラスの設定処理 ---
//==================================================================================
void CMealManager::SetupDirector(void)
{ // 各インスタンス割り当て
	m_pEatingDirector->BindCameras(m_pCameras, m_pCamPlayer, m_pCamField);
	m_pEatingDirector->BindScore(CObject::FindAnyObjectByType<CScore>());
	m_pEatingDirector->BindScreenEffect(CObject::FindAnyObjectByType<CScreenEffect>());
	m_pEatingDirector->BindSound(CServiceLocator::GetSound());
	m_pEatingDirector->BindPlayer(m_pPlayer);
	m_pEatingDirector->BindStage(m_pStage);
}

//==================================================================================
// --- アイテムの生成・監視登録処理 ---
//==================================================================================
void CMealManager::SpawnItems(const int nNumItem)
{ // アイテムを生成
	decltype(m_vItems) vNewItems;
	vNewItems = m_pItemSpawner->Generate(nNumItem,
		m_pStage,
		*m_pPlayer->GetPosition(),
		m_vItems,
		m_pEatingRule->GetOffset());

	// 生成されたアイテムを挿入
	m_vItems.reserve(m_vItems.size() + vNewItems.size());
	m_vItems.insert(m_vItems.end(), vNewItems.begin(), vNewItems.end());

	for (auto &items : vNewItems)
	{ // 死亡通知を受け取るため、オブザーバーに登録
		items.second->AddObserver(this);
	}
}