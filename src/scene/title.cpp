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
#include "game/lcd/lcdBackground.h"
#include "sound/sound.h"
#include "util/util.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view LOGO_PATH = "data/TEXTURE/title_logo.png";		// タイトルロゴ
	const Vector3 ROTATE_SPD = Vector3(0.0f, 0.01f, 0.005f);		// キャラクターの回転速度
	const Color BACKGROUND_COLOR = Color(1.0f, 1.0f, 1.0f, 0.5f);	// 背景の色
	const Vector3 PRESS_ENTER_POS = Vector3(SCREEN_MIDDLE.x, 600.0f, 0.0f);	// 「PRESS ENTER」の位置
	const Vector2 PRESS_ENTER_SIZE = Vector2(300.0f, 50.0f);				// 「PRESS ENTER」のサイズ
	const Vector3 LOGO_POS = Vector3(SCREEN_MIDDLE.x, 275.0f, 0.0f);	// タイトルロゴの位置
	const Vector2 LOGO_SIZE = Vector2(650.0f, 550.0f);				// タイトルロゴのサイズ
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
{
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CTitle::Update(const ManagerContext::SceneContext &sceneContext)
{
	CInputKeyboard *pKeyboard = sceneContext.pInputSystem->GetKeyboard();
	CJoypad *pJoypad = sceneContext.pInputSystem->GetJoypad();
	bool bIsTransition = sceneContext.pTransition->GetState() != CSceneTransition::STATE::STAY;

	if ((pKeyboard->GetTrigger(DIK_RETURN)
		|| pJoypad->GetTrigger(CJoypad::KEY::A)
		|| pJoypad->GetTrigger(CJoypad::KEY::START))
		&& bIsTransition == false)
	{ // 遷移中でなく、Enterを押されたら遷移
		CServiceLocator::GetSound()->Play(CSound::LABEL::SE_BITE);

		// ゲームシーンの設定を作成して遷移 (TODO : ルール選択の結果を反映する)
		auto pSetting = std::make_unique<CGameSetting>();
#ifdef _DEBUG
		if(pKeyboard->GetPress(DIK_1)) pSetting->rule = CGameRule::RULE::CONVEYOR;
		else if(pKeyboard->GetPress(DIK_2)) pSetting->rule = CGameRule::RULE::POOL;
		else pSetting->rule = CGameRule::RULE::POOL;
#else
		pSetting->rule = CGameRule::RULE::CONVEYOR;
#endif
		sceneContext.pTransition->StartTransition(sceneContext.TRANSITION_FRAME, MODE::GAME, std::move(pSetting));
	}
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
	auto pMapLoader = std::make_unique<CMapLoader>();		// マップ読み込みインスタンス
	pMapLoader->BindTextureLoader(sceneContext.pRenderContext->pTexture);
	pMapLoader->Load("data/SCRIPT/title_system.ini");

	// イントロ用カメラを設置 (フォーカスはイントロステートで行う)
	pCameraHolder->Add(CCamera::Create(CAMERA_POS_V, VECTOR3_NULL));

	// タブレット画面の背景関連作成
	CLcdBackground::Create("")->SetColor(COLOR_ONE);
	CObject2DLcd::Create(Vector3(SCREEN_MIDDLE.x, 25.0f, 0.0f),
		Vector2(SCREEN_SIZE.x, 50.0f))->BindTexture(sceneContext.pRenderContext->pTexture->Register("data/TEXTURE/tablet/status_aria.png"));

	// BGM再生
	CServiceLocator::GetSound()->Play(CSound::LABEL::BGM_TITLE);
}