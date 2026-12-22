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
#include "lcd/lcdBackground.h"
#include "lcd/statusBar.h"
#include "game/player/player.h"
#include "lcd/book.h"
#include "game/player/playerCamera.h"
#include "game/stage/stage.h"
#include "game/stage/mapLoader.h"
#include "game/stage/foodBackground.h"
#include "game/state/gameInGame.h"
#include "game/state/gameIntroduce.h"
#include "game/state/gameIntroduceCamera.h"
#include "game/spring.h"
#include "effect/screenEffect.h"
#include "render/texture.h"
#include "render/camera/camera.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view SERVER_IPADDRESS = "127.0.0.1";		// ランキングサーバーのIPアドレス
	constexpr u_short SERVER_PORT = 22333;							// ランキングサーバーのポート番号
	const Color DAMAGE_FLASH_COLOR = Color(1.0f, 0.0f, 0.0f, 0.0f);	// スクリーンエフェクトの色
	constexpr float DAMAGE_FLASH_FRAME = 60.0f;		// スクリーンエフェクトの時間 (フレーム)
	const Vector3 FIELD_CAMERA_POS = Vector3(0.0f, 1500.0f, -400.0f);	// フィールドカメラの視点
	const Vector3 INTRODUCE_CAMERA_POS = Vector3(0.0f, 1086.4f, -0.1f);	// イントロ用カメラの初期視点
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
	CCameraHolder *pCameraHolder = m_owner.GetCameraHolder();
	if (pKeyboard->GetTrigger(DIK_NUMPAD1) && pCameraHolder->GetCamera(0) != nullptr)
	{
		pCameraHolder->SetFocus(pCameraHolder->GetCamera(0));
	}
	else if (pKeyboard->GetTrigger(DIK_NUMPAD2) && pCameraHolder->GetCamera(1) != nullptr)
	{
		pCameraHolder->SetFocus(pCameraHolder->GetCamera(1));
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
{ // 開始処理
	if (FAILED(Start(sceneContext))) return E_FAIL;

	// デバッグ処理の生成
	m_pDebugEntry = std::make_unique<CDebugEntry>(*this);

	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CGame::Uninit(void)
{ // 現在のステートを終了
	m_stateMachine.Exit(this);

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

	// ステートの更新
	m_stateMachine.Update(this);
	return;

	CTimer *pTimer = CTimer::Find();		// タイマー (インゲームに入るまでは生成されていない)
	if (pTimer != nullptr
		&& pTimer->GetTimer() <= 0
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
{
}

//==================================================================================
// --- 通知処理 ---
//==================================================================================
void CGame::Notified(const CObject *pSender, std::string_view message, const std::any &args)
{ // 死亡メッセージではなければスキップ
	if (CObject::IsDeathMessage(message) == false) return;

	// 死んだ方のポインタをnull初期化
	if (m_pPlayer == pSender) m_pPlayer = nullptr;
	else if (m_pStage == pSender) m_pStage = nullptr;
	else std::erase(m_vpSpring, pSender);
}

//==================================================================================
// --- 開始時処理 ---
//==================================================================================
HRESULT CGame::Start(const ManagerContext::SceneContext &sceneContext)
{ // フィールドカメラを設置 (追加順はCAMERAの番号と合わせる)
	CCameraHolder *pCameraHolder = GetCameraHolder();
	pCameraHolder->Add(CCamera::Create(FIELD_CAMERA_POS, VECTOR3_NULL));

	// マップ読み込み
	auto pMapLoader = std::make_unique<CMapLoader>(sceneContext.pRenderContext->pTexture);		// マップ読み込みインスタンス
	pMapLoader->Load("data/SCRIPT/system.ini");

	m_pPlayer = CPlayer::Find();		// プレイヤーを取得
	if (m_pPlayer != nullptr)
	{ // 取得に成功していれば、プレイヤーを無効にし監視登録
		m_pPlayer->SetEnable(false);
		m_pPlayer->AddObserver(this);
	}

	m_pStage = CStage::Find();		// ステージを取得
	if (m_pStage != nullptr)
	{ // 取得に成功していれば、監視登録
		m_pStage->AddObserver(this);
	}

	m_vpSpring = CObject::FindObjectsByType<CSpring>(CSpring::GetDefaultPriority());
	for (CSpring *pSpring : m_vpSpring)
	{ 
		if (pSpring != nullptr)
		{ // 取得に成功していれば、監視登録 + 無効化
			pSpring->AddObserver(this);
			pSpring->SetEnable(false);
		}
	}

	// プレイヤーカメラを設置してフォーカス
	CPlayerCamera *pCamPlayer = pCameraHolder->Add(CPlayerCamera::Create(m_pPlayer));
	if (pCamPlayer != nullptr) pCameraHolder->SetFocus(pCamPlayer);

	// イントロ用カメラを設置 (フォーカスはイントロステートで行う)
	pCameraHolder->Add(CGameIntroduceCamera::Create(INTRODUCE_CAMERA_POS, VECTOR3_NULL));

	// スクリーンエフェクト生成
	CScreenEffect::Create(DAMAGE_FLASH_COLOR, DAMAGE_FLASH_FRAME);

	// ゲーム設定を保持 (ゲームルールの生成時に、インゲームステートが参照する)
	const CGameSetting *pSetting = CSceneSetting::SettingCast<CGameSetting>(sceneContext.pSceneSetting);
	if (pSetting != nullptr) m_pGameSetting = std::make_unique<CGameSetting>(*pSetting);

	// バックの食べ物出現
	CFoodBackground::Create();

	// タブレット画面の背景関連作成
	CLcdBackground::Create("")->SetColor(COLOR_ONE);
	CStatusBar::Create(Vector3(SCREEN_MIDDLE.x, 25.0f, 0.0f),
		Vector2(SCREEN_SIZE.x, 50.0f))->BindTexture(sceneContext.pRenderContext->pTexture->Register("data/TEXTURE/tablet/status_aria.png"));

	// インゲームステートを開始 (カメラやプレイヤー等を参照するため、最後に行う)
	m_stateMachine.ChangeState(std::make_unique<CGameIntroduce>());

	return S_OK;
}