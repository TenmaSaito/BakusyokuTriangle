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
#include "game/lcd/book.h"
#include "game/player/playerCamera.h"
#include "game/stage/mapLoader.h"
#include "game/stage/foodBackground.h"
#include "effect/screenEffect.h"
#include "sound/sound.h"
#include "render/texture.h"
#include "render/camera/camera.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view SERVER_IPADDRESS = "127.0.0.1";		// ランキングサーバーのIPアドレス
	constexpr u_short SERVER_PORT = 22333;							// ランキングサーバーのポート番号
	constexpr std::string_view NUMBER_TEXTURE = "data/TEXTURE/voltNumber003.png";	// 数値のテクスチャ
	const Color DAMAGE_FLASH_COLOR = Color(1.0f, 0.0f, 0.0f, 0.0f);	// スクリーンエフェクトの色
	constexpr float DAMAGE_FLASH_FRAME = 60.0f;		// スクリーンエフェクトの時間 (フレーム)
	const Vector3 SCORE_POS = Vector3(SCREEN_MIDDLE.x * 1.35f, 30.0f, 0.0f);	// スコアの位置 (左上)
	const Vector2 SCORE_SIZE = Vector2(350.0f, 70.0f);	// スコアの表示サイズ
	constexpr int SCORE_DIGIT = 8;			// スコアの桁数
	const Vector3 FIELD_CAMERA_POS = Vector3(0.0f, 1500.0f, -400.0f);	// フィールドカメラの視点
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
HRESULT CGame::Start(const ManagerContext::SceneContext &sceneContext)
{ // フィールドカメラを設置 (追加順はCAMERAの番号と合わせる)
	CCameraHolder &cameras = GetCameras();
	cameras.Add(CCamera::Create(FIELD_CAMERA_POS, VECTOR3_NULL));

	// マップ読み込み
	auto pMapLoader = std::make_unique<CMapLoader>();		// マップ読み込みインスタンス
	pMapLoader->BindTextureLoader(sceneContext.pRenderContext->pTexture);
	pMapLoader->Load("data/SCRIPT/system.ini");

	// プレイヤーカメラを設置してフォーカス
	CPlayerCamera *pCamPlayer = cameras.Add(CPlayerCamera::Create(CObject::FindAnyObjectByType<CPlayer>()));
	if (pCamPlayer != nullptr) cameras.SetFocus(pCamPlayer);

	// スクリーンエフェクト生成
	CScreenEffect::Create(DAMAGE_FLASH_COLOR, DAMAGE_FLASH_FRAME);

	// スコア表示生成
	CScore::Create(sceneContext.pRenderContext->pTexture->Register(NUMBER_TEXTURE),
		SCORE_POS,
		SCORE_SIZE,
		SCORE_DIGIT);

	// ゲームルールの生成 (上で生成したカメラやプレイヤー等を参照するため、この位置で行う)
	const CGameSetting *pSetting = CSceneSetting::SettingCast<CGameSetting>(sceneContext.pSceneSetting);
	const CGameRule::RULE rule = (pSetting != nullptr) ? pSetting->rule : CGameSetting().rule;		// 設定が無い場合はデフォルトのルール
	m_pRule.reset(CGameRule::Create(this, rule, sceneContext));
	if (m_pRule == nullptr) return E_FAIL;

	// バックの食べ物出現
	CFoodBackground::Create();

	// タブレット画面の背景関連作成
	CLcdBackground::Create("")->SetColor(COLOR_ONE);
	CObject2DLcd::Create(Vector3(SCREEN_MIDDLE.x, 25.0f, 0.0f),
		Vector2(SCREEN_SIZE.x, 50.0f))->BindTexture(sceneContext.pRenderContext->pTexture->Register("data/TEXTURE/tablet/status_aria.png"));

	// カーソル生成 (ルールが生成したCMealManagerを参照する)
	CCursor::Create(CObject::FindAnyObjectByType<CPlayer>(),
		CObject::FindAnyObjectByType<CMealManager>(),
		*CObject::FindAnyObjectByType<CStage>()->GetSize());

	// 本を生成
	CBook::Create(SCREEN_MIDDLE, Vector2(640.0f, 320.0f));

	// BGM再生
	CServiceLocator::GetSound()->Play(CSound::LABEL::BGM_INGAME);

	return S_OK;
}