//==================================================================================
// 
// リザルトシーンのソースファイル [result.cpp]
// Author : TENMA SAITO
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "scene/result.h"
#include "scene/resultSetting.h"
#include "scene/rankingSetting.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "input/inputKeyboard.h"
#include "input/joypad.h"
#include "sound/sound.h"
#include "render/texture.h"
#include "render/camera/camera.h"
#include "game/stage/mapLoader.h"
#include "lcd/lcdBackground.h"
#include "lcd/statusBar.h"
#include "ui/score.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	const Vector3 CAMERA_POS_V = Vector3(0.0f, 1086.4f, -0.1f);		// カメラの視点
	constexpr int BG_FADE_FRAME = 120;		// 背景が不透明になるまでのフレーム

	constexpr std::string_view HEADER_TEXTURE = "data/TEXTURE/tablet/result/info.png";	// 見出しのテクスチャ
	const Vector3 HEADER_POS = Vector3(640.0f, 135.0f, 0.0f);		// 見出しの位置
	const Vector2 HEADER_SIZE = Vector2(800.0f, 133.0f);			// 見出しの表示サイズ

	constexpr std::string_view CHARA_TEXTURE = "data/TEXTURE/tablet/odebu_chara.png";		// キャラクターのテクスチャ
	const Vector3 CHARA_POS = Vector3(175.0f, 517.0f, 0.0f);		// キャラクターの位置 (左下)
	const Vector2 CHARA_SIZE = Vector2(480.0f, 501.0f);				// キャラクターの表示サイズ

	constexpr std::string_view NUMBER_TEXTURE = "data/TEXTURE/voltNumber003.png";	// 数値のテクスチャ
	constexpr int SCORE_DIGIT = 8;			// スコアの桁数
	const Vector3 SCORE_POS = Vector3(355.0f, 370.0f, 0.0f);		// スコアの位置 (左上)
	const Vector2 SCORE_SIZE = Vector2(720.0f, 120.0f);				// スコアの表示サイズ

	constexpr std::string_view SCORE_UNIT_TEXTURE = "data/TEXTURE/tablet/kcal.png";		// スコアの単位 (kcal) のテクスチャ
	const Vector3 SCORE_UNIT_POS = Vector3(1173.5f, 438.0f, 0.0f);	// スコアの単位の位置 (数字の下端に揃える)
	const Vector2 SCORE_UNIT_SIZE = Vector2(167.0f, 92.0f);			// スコアの単位の表示サイズ
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CResult::CResult()
{ // メンバ変数をクリア
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CResult::~CResult()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CResult::Init(const ManagerContext::SceneContext &sceneContext)
{ // 開始処理
	Start(sceneContext);
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CResult::Uninit(void)
{
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CResult::Update(const ManagerContext::SceneContext &sceneContext)
{
	if (m_nCounterFrame < BG_FADE_FRAME)
	{ // 背景のα値を増加させ、不透明になるまで待機
		m_nCounterFrame++;
		m_pBg->SetAlpha(static_cast<float>(m_nCounterFrame) / static_cast<float>(BG_FADE_FRAME));
		return;
	}

	CManager *pManager = CManager::GetInstance();
	CInputKeyboard *pKeyboard = CServiceLocator::GetInputKeyboard();
	CJoypad *pJoypad = CServiceLocator::GetJoypad();

	if ((pKeyboard->GetTrigger(DIK_RETURN)
		|| pJoypad->GetTrigger(CJoypad::KEY::A)
		|| pJoypad->GetTrigger(CJoypad::KEY::START))
		&& pManager->IsTransition() == false
		&& pManager->GetEnablePause() == false)
	{ // 遷移中でもポーズ中でもなく、Enterが押されたらスコアを渡してランキングへ
		auto pSetting = std::make_unique<CRankingSetting>();		// ランキングの設定
		pSetting->m_nScore = m_nScore;

		// ランキングへ遷移 (シーンごと破棄されるため、この後に処理を書かない)
		pManager->SetMode(CScene::MODE::RANKING, std::move(pSetting));
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CResult::Draw(const ManagerContext::SceneContext &sceneContext)
{
}

//==================================================================================
// --- 開始時処理 ---
//==================================================================================
void CResult::Start(const ManagerContext::SceneContext &sceneContext)
{ // カメラを設置 (ランキングと同じ位置)
	GetCameraHolder()->Add(CCamera::Create(CAMERA_POS_V, VECTOR3_NULL));

	// マップ読み込み
	auto pMapLoader = std::make_unique<CMapLoader>(sceneContext.pRenderContext->pTexture);		// マップ読み込みインスタンス
	pMapLoader->Load("data/SCRIPT/title_system.ini");

	// 今回のスコアを保持
	const CResultSetting *pSetting = CSceneSetting::SettingCast<CResultSetting>(sceneContext.pSceneSetting);
	if (pSetting != nullptr) m_nScore = pSetting->m_nScore;

	// タブレット画面の背景関連作成
	CLcdBackground::Create("")->SetColor(COLOR_ONE);
	CStatusBar::Create(Vector3(SCREEN_MIDDLE.x, 25.0f, 0.0f),
		Vector2(SCREEN_SIZE.x, 50.0f))->BindTexture(sceneContext.pRenderContext->pTexture->Register("data/TEXTURE/tablet/status_aria.png"));

	// BGM再生
	CServiceLocator::GetSound()->Play(CSound::LABEL::BGM_RESULT);

	// 背景ポリゴンを透明で生成 (更新処理で不透明にする)
	m_pBg = CObject2DLcd::Create(SCREEN_MIDDLE, SCREEN_SIZE);
	m_pBg->SetColor(Color(0.5f, 0.5f, 0.7f, 0.0f));

	// 見出しを生成
	CObject2DLcd::Create(CObject2DLcd::Info{ HEADER_POS, HEADER_SIZE, HEADER_TEXTURE });

	// キャラクターを生成
	CObject2DLcd::Create(CObject2DLcd::Info{ CHARA_POS, CHARA_SIZE, CHARA_TEXTURE });

	// 今回のスコアと単位を生成
	CScore::Create(sceneContext.pRenderContext->pTexture->Register(NUMBER_TEXTURE), SCORE_POS, SCORE_SIZE, SCORE_DIGIT, m_nScore);
	CObject2DLcd::Create(CObject2DLcd::Info{ SCORE_UNIT_POS, SCORE_UNIT_SIZE, SCORE_UNIT_TEXTURE });
}