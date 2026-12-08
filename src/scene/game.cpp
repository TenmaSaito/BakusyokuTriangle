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

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view SERVER_IPADDRESS = "127.0.0.1";		// ランキングサーバーのIPアドレス
	constexpr u_short SERVER_PORT = 22333;							// ランキングサーバーのポート番号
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
{ // 開始処理
	Start(sceneContext);

	// ゲームルールの生成 (設定が無い場合はデフォルトのルール)
	const CGameSetting *pSetting = CSceneSetting::SettingCast<CGameSetting>(sceneContext.pSceneSetting);
	const CGameRule::RULE rule = (pSetting != nullptr) ? pSetting->rule : CGameSetting().rule;
	m_pRule.reset(CGameRule::Create(this, rule, sceneContext));
	if (m_pRule == nullptr) return E_FAIL;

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

#ifdef _DEBUG
	// テンキーの番号で、追加順のカメラにフォーカスを切り替え (1 : フィールド, 2 : プレイヤー)
	CCameraHolder &cameras = GetCameras();
	if (pKeyboard->GetTrigger(DIK_NUMPAD1) && cameras.GetCamera(0) != nullptr)
	{
		cameras.SetFocus(cameras.GetCamera(0));
	}
	else if (pKeyboard->GetTrigger(DIK_NUMPAD2) && cameras.GetCamera(1) != nullptr)
	{
		cameras.SetFocus(cameras.GetCamera(1));
	}
#endif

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
{
}