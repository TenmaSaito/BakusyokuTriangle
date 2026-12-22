//==================================================================================
// 
// タイトルシーンのソースファイル [title.cpp]
// Author : TENMA SAITO
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "scene/title.h"
#include "object/2d/object2D.h"
#include "object/3d/objectX.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "input/inputKeyboard.h"
#include "input/joypad.h"
#include "render/texture.h"
#include "render/camera/camera.h"
#include "scene/transition/sceneTransition.h"
#include "scene/gameSetting.h"
#include "game/stage/foodBackground.h"
#include "game/stage/mapLoader.h"
#include "game/state/gameIntroduceCamera.h"
#include "sound/sound.h"
#include "util/util.h"
#include "lcd/appIcon.h"
#include "title/state/titlePressEnter.h"
#include "title/state/titleIntroduce.h"
#include "title/titleUILoader.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view UI_SCRIPT_PATH = "data/SCRIPT/titleUIInLCD.ini";	// タイトルUIの配置ファイルのパス
	const Vector3 ROTATE_SPD = Vector3(0.0f, 0.01f, 0.005f);		// キャラクターの回転速度
	const Color BACKGROUND_COLOR = Color(1.0f, 1.0f, 1.0f, 0.5f);	// 背景の色
	const Vector3 CAMERA_POS_R = Vector3(0.0f, 300.0f, 0.0f);			// カメラの注視点
	const Vector3 CHARACTER_POS = Vector3(50.0f, 300.0f, -200.0f);	// キャラクターの位置
	const Vector3 CAMERA_POS_V = Vector3(0.0f, 1086.4f, -0.1f);		// カメラの視点
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CTitle::CTitle()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CTitle::~CTitle()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CTitle::Init(const ManagerContext::SceneContext &sceneContext)
{ // 開始処理
	Start(sceneContext);

	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CTitle::Uninit(void)
{ // 現在のステートを終了
	m_stateMachine.Exit(this);
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CTitle::Update(const ManagerContext::SceneContext &sceneContext)
{ // ステートの更新
	m_stateMachine.Update(this);
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CTitle::Draw(const ManagerContext::SceneContext &sceneContext)
{
}

//==================================================================================
// --- 開始時処理 ---
//==================================================================================
void CTitle::Start(const ManagerContext::SceneContext &sceneContext)
{
	CCameraHolder *pCameraHolder = GetCameraHolder();

	// マップ読み込み
	auto pMapLoader = std::make_unique<CMapLoader>(sceneContext.pRenderContext->pTexture);		// マップ読み込みインスタンス
	pMapLoader->Load("data/SCRIPT/title_system.ini");

	// イントロ用カメラを設置 (フォーカスはイントロステートで行う)
	pCameraHolder->Add(CCamera::Create(CAMERA_POS_V, VECTOR3_NULL));

	// タブレット画面のUIを配置
	auto pUILoader = std::make_unique<CTitleUILoader>(sceneContext.pRenderContext->pTexture);		// タイトルUI読み込みインスタンス
	pUILoader->Load(UI_SCRIPT_PATH);

	// BGM再生
	CServiceLocator::GetSound()->Play(CSound::LABEL::BGM_TITLE);

	// 入力待ちステートを開始
	m_stateMachine.ChangeState(std::make_unique<CTitleIntroduce>());
}