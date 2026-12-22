//==================================================================================
//
// ランキングシーンのソースファイル [ranking.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "scene/ranking.h"
#include "scene/rankingSetting.h"
#include "object/2d/object2D.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "sound/sound.h"
#include "input/inputKeyboard.h"
#include "input/joypad.h"
#include "render/texture.h"
#include "render/camera/camera.h"
#include "network/rankingClient.h"
#include "ui/score.h"
#include "game/stage/mapLoader.h"
#include "game/stage/foodBackground.h"
#include "lcd/lcdBackground.h"
#include "lcd/statusBar.h"
#include "ranking/state/rankingConnecting.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view SERVER_IPADDRESS = "127.0.0.1";		// ランキングサーバーのIPアドレス
	constexpr u_short SERVER_PORT = 22333;							// ランキングサーバーのポート番号
	constexpr std::string_view NUMBER_TEXTURE = "data/TEXTURE/voltNumber003.png";	// 数値のテクスチャ
	constexpr int RANK_DIGIT = 1;			// 順位の桁数
	constexpr int SCORE_DIGIT = 8;			// スコアの桁数
	const Vector2 RANK_SIZE = Vector2(60.0f, 80.0f);		// 順位の表示サイズ
	const Vector2 SCORE_SIZE = Vector2(480.0f, 80.0f);		// スコアの表示サイズ
	constexpr float RANK_SPACE = 40.0f;		// 順位とスコアの間隔
	constexpr float LINE_SPACE = 110.0f;	// 各順位の行間
	constexpr float TOP_POS_Y = 100.0f;		// 1位のY座標

	constexpr std::string_view RANK_UNIT_TEXTURE = "data/TEXTURE/rank.png";		// 「位」文字のテクスチャ
	const Vector2 RANK_UNIT_SIZE = Vector2(60.0f, 80.0f);			// 「位」文字の表示サイズ
	const Color BACKGROUND_COLOR = Color(1.0f, 1.0f, 1.0f, 0.5f);	// 背景の色
	const Vector3 CAMERA_POS_V = Vector3(0.0f, 1086.4f, -0.1f);		// カメラの視点
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CRanking::CRanking()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CRanking::~CRanking()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CRanking::Init(const ManagerContext::SceneContext &sceneContext)
{ // 開始処理
	Start(sceneContext);
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CRanking::Uninit(void)
{ // 現在のステートを終了
	m_stateMachine.Exit(this);
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CRanking::Update(const ManagerContext::SceneContext &sceneContext)
{
	CManager *pManager = CManager::GetInstance();
	CInputKeyboard *pKeyboard = CServiceLocator::GetInputKeyboard();
	CJoypad *pJoypad = CServiceLocator::GetJoypad();

	// ステートの更新
	m_stateMachine.Update(this);

	if ((pKeyboard->GetTrigger(DIK_RETURN)
		|| pJoypad->GetTrigger(CJoypad::KEY::A)
		|| pJoypad->GetTrigger(CJoypad::KEY::START))
		&& pManager->IsTransition() == false
		&& m_bConnecting == false)
	{ // 遷移中でもサーバーに接続中でもなく、Enterが押されたら遷移
		CServiceLocator::GetSound()->Play(CSound::LABEL::SE_BITE);
		pManager->SetMode(MODE::TITLE);
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CRanking::Draw(const ManagerContext::SceneContext &sceneContext)
{
}

//==================================================================================
// --- 開始時処理 ---
//==================================================================================
void CRanking::Start(const ManagerContext::SceneContext &sceneContext)
{ // カメラを設置 (タイトルと同じ位置)
	GetCameraHolder()->Add(CCamera::Create(CAMERA_POS_V, VECTOR3_NULL));

	// マップ読み込み
	auto pMapLoader = std::make_unique<CMapLoader>(sceneContext.pRenderContext->pTexture);		// マップ読み込みインスタンス
	pMapLoader->Load("data/SCRIPT/title_system.ini");

	// ランキング設定を保持
	const CRankingSetting *pSetting = CSceneSetting::SettingCast<CRankingSetting>(sceneContext.pSceneSetting);
	if (pSetting != nullptr) m_pRankingSetting = std::make_unique<CRankingSetting>(*pSetting);

	// タブレット画面の背景関連作成
	CLcdBackground::Create("")->SetColor(COLOR_ONE);
	CStatusBar::Create(Vector3(SCREEN_MIDDLE.x, 25.0f, 0.0f),
		Vector2(SCREEN_SIZE.x, 50.0f))->BindTexture(sceneContext.pRenderContext->pTexture->Register("data/TEXTURE/tablet/status_aria.png"));

	// BGM再生
	CServiceLocator::GetSound()->Play(CSound::LABEL::BGM_RESULT);

	// 接続中ステートを開始 (ランキング設定を参照するため、設定の保持後に行う)
	m_stateMachine.ChangeState(std::make_unique<CRankingConnecting>());
}

//==================================================================================
// --- ランキング生成処理 ---
//==================================================================================
void CRanking::CreateRanking(const ManagerContext::SceneContext &sceneContext)
{ // ランキングをサーバーから取得
	std::array<int, MAX_RANKING> aScore = {};		// 取得したスコア
	auto pRankingClient = std::make_unique<CRankingClient>();
	if (SUCCEEDED(pRankingClient->Init(SERVER_IPADDRESS, SERVER_PORT)))
	{ // 初期化成功時のみ取得
		pRankingClient->Get(&aScore);
		pRankingClient->Uninit();
	}

	int nIdxTexture = CServiceLocator::GetTexture()->Register(NUMBER_TEXTURE);		// 数値のテクスチャインデックス
	const float fRowWidth = RANK_SIZE.x + RANK_UNIT_SIZE.x + RANK_SPACE + SCORE_SIZE.x;	// 行全体の幅
	const float fLeft = SCREEN_MIDDLE.x - fRowWidth * 0.5f;		// 行の左端

	for (int nCntRank = 0; nCntRank < MAX_RANKING; nCntRank++)
	{
		float fPosY = TOP_POS_Y + LINE_SPACE * nCntRank;		// 行のY座標 (上端)

		// 順位を生成
		CScore::Create(nIdxTexture,
			Vector3(fLeft, fPosY, 0.0f),
			RANK_SIZE,
			RANK_DIGIT,
			nCntRank + 1);

		// 「位」の文字を生成 (Object2Dは中心座標で配置)
		CObject2DLcd::Info rankUnit = {};
		rankUnit.pos = Vector3(fLeft + RANK_SIZE.x + RANK_UNIT_SIZE.x * 0.5f,
			fPosY + RANK_UNIT_SIZE.y * 0.5f,
			0.0f);
		rankUnit.size = RANK_UNIT_SIZE;
		rankUnit.texturePath = RANK_UNIT_TEXTURE;
		CObject2DLcd::Create(rankUnit);

		// スコアを生成
		CScore::Create(nIdxTexture,
			Vector3(fLeft + RANK_SIZE.x + RANK_UNIT_SIZE.x + RANK_SPACE, fPosY, 0.0f),
			SCORE_SIZE,
			SCORE_DIGIT,
			aScore[nCntRank]);
	}
}
