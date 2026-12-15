//==================================================================================
// 
// ゲームシーンのソースファイル [game.cpp]
// Author : TENMA SAITO
// Date   : 2026/9/28
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "scene/game.h"
#include "scene/gameSetting.h"
#include "network/rankingClient.h"
#include "ui/score.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "input/inputKeyboard.h"
#include "input/joypad.h"
#include "ui/timer.h"
#include "util/filestream.h"
#include "debug/debug.h"
#include "game/lcd/lcdBackground.h"
#include "game/lcd/cursor.h"
#include "game/item/mealManager.h"
#include "game/player/player.h"
#include "game/stage/stage.h"
#include "render/texture.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view SERVER_IPADDRESS = "127.0.0.1";		// ランキングサーバーのIPアドレス
	constexpr u_short SERVER_PORT = 22333;							// ランキングサーバーのポート番号
}
	
//**********************************************************************************
// *** ゲームシーンのデバッグ処理クラス ***
//**********************************************************************************
class CGame::CDebugEntry : public IDebugEntry
{
public:
	explicit CDebugEntry(CGame &owner) : m_owner(owner) {}
	void Update(const ManagerContext::RenderContext &context) override;

private:
	CGame &m_owner;		// 所有者
};

//==================================================================================
// --- デバッグ処理の更新 ---
//==================================================================================
void CGame::CDebugEntry::Update(const ManagerContext::RenderContext &)
{
	// テンキーの番号で、追加順のカメラにフォーカスを切り替え (1 : フィールド, 2 : プレイヤー)
	CInputKeyboard *pKeyboard = CServiceLocator::GetInputKeyboard();
	CCameraHolder &cameras = m_owner.GetCameras();
	if (pKeyboard->GetTrigger(DIK_NUMPAD1) && cameras.GetCamera(0) != nullptr)
	{
		cameras.SetFocus(cameras.GetCamera(0));
	}
	else if (pKeyboard->GetTrigger(DIK_NUMPAD2) && cameras.GetCamera(1) != nullptr)
	{
		cameras.SetFocus(cameras.GetCamera(1));
	}
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CGame::CGame()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CGame::~CGame()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CGame::Init(const ManagerContext::SceneContext &sceneContext)
{ // ゲームルールの生成 (設定が無い場合はデフォルトのルール)
	const CGameSetting *pSetting = CSceneSetting::SettingCast<CGameSetting>(sceneContext.pSceneSetting);
	const CGameRule::RULE rule = (pSetting != nullptr) ? pSetting->rule : CGameSetting().rule;
	m_pRule.reset(CGameRule::Create(this, rule, sceneContext));
	if (m_pRule == nullptr) return E_FAIL;

	// 開始処理
	Start(sceneContext);

	// デバッグ処理の生成
	m_pDebugEntry = std::make_unique<CDebugEntry>(*this);

	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CGame::Uninit(void)
{ // ゲームルールの破棄
	if (m_pRule != nullptr)
	{
		m_pRule->Uninit(this);
		m_pRule.reset();
	}

	// デバッグ処理の破棄
	m_pDebugEntry.reset();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CGame::Update(const ManagerContext::SceneContext &sceneContext)
{
	CManager *pManager = CManager::GetInstance();
	CInputKeyboard *pKeyboard = CServiceLocator::GetInputKeyboard();
	CJoypad *pJoypad = CServiceLocator::GetJoypad();

	if ((pKeyboard->GetTrigger(DIK_P)
		|| pJoypad->GetTrigger(CJoypad::KEY::START))
		&& pManager->IsTransition() == false)
	{
		pManager->SetEnablePause(!pManager->GetEnablePause());
	}

	// ゲームルールの更新
	if (m_pRule != nullptr) m_pRule->Update(this, sceneContext);

	if (CTimer::Find()->GetTimer() <= 0
		&& CManager::GetInstance()->IsTransition() == false)
	{
		auto pRankingClient = std::make_unique<CRankingClient>();
		auto pScore = CObject::FindAnyObjectByType<CScore>();
		if (SUCCEEDED(pRankingClient->Init(SERVER_IPADDRESS, SERVER_PORT)))
		{ // 初期化成功時のみ送信
			pRankingClient->Send(pScore->GetScore());
			pRankingClient->Uninit();
		}

		auto pFile = std::make_unique<CFileStream>();
		if (pFile->Open("data/bin/current.bin", CFileStream::MODE::WRITE, true))
		{ // ファイルに書き出し
			pFile->WriteType(pScore->GetScore());
			pFile->Close();
		}

		// 画面を遷移させる
		CManager::GetInstance()->SetTransition(MODE::RANKING);
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CGame::Draw(const ManagerContext::SceneContext &sceneContext)
{ // ゲームルールの描画
	if (m_pRule != nullptr) m_pRule->Draw(this, sceneContext);
}

//==================================================================================
// --- 開始時処理 ---
//==================================================================================
void CGame::Start(const ManagerContext::SceneContext &sceneContext)
{ // タブレット画面の背景関連作成
	CLcdBackground::Create("")->SetColor(COLOR_ONE);
	CObject2DLcd::Create(Vector3(SCREEN_MIDDLE.x, 25.0f, 0.0f),
		Vector2(SCREEN_SIZE.x, 50.0f))->BindTexture(sceneContext.pRenderContext->pTexture->Register("data/TEXTURE/tablet/status_aria.png"));
	CCursor::Create(CObject::FindAnyObjectByType<CPlayer>(),
		CObject::FindAnyObjectByType<CMealManager>(),
		*CObject::FindAnyObjectByType<CStage>()->GetSize());
}