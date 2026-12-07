//==================================================================================
// 
// プールルールのソースファイル [pool.cpp]
// Author : TENMA SAITO
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/rule/pool.h"
#include "scene/game.h"
#include "game/stage/mapLoader.h"
#include "game/item/mealManager.h"
#include "game/player/player.h"
#include "game/stage/stage.h"
#include "effect/screenEffect.h"
#include "ui/score.h"
#include "sound/sound.h"
#include "render/texture.h"
#include "render/camera.h"
#include "game/player/playerCamera.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "game/stage/foodBackground.h"
#include "game/spring.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view NUMBER_TEXTURE = "data/TEXTURE/voltNumber003.png";	// 数値のテクスチャ
	constexpr ConstColor DAMAGE_FLASH_COLOR = ConstColor(1.0f, 0.0f, 0.0f, 0.0f);	// スクリーンエフェクトの色
	constexpr float DAMAGE_FLASH_FRAME = 60.0f;		// スクリーンエフェクトの時間 (フレーム)
	constexpr ConstVector3 SCORE_POS = ConstVector3(SCREEN_MIDDLE.x * 1.35f, 30.0f, 0.0f);	// スコアの位置 (左上)
	constexpr ConstVector2 SCORE_SIZE = ConstVector2(350.0f, 70.0f);	// スコアの表示サイズ
	constexpr int SCORE_DIGIT = 8;			// スコアの桁数
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CPool::CPool()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CPool::~CPool()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CPool::Init(CGame *pGame, const ManagerContext::SceneContext &sceneContext)
{ // フィールドカメラを設置 (カメラはゲームシーンが所有する)
	CCameraHolder &cameras = pGame->GetCameras();
	CCamera *pCamField = cameras.Add(CCamera::Create(Vector3(0.0f, 1500.0f, -400.0f), VECTOR3_NULL));

	// マップ読み込み
	auto pMapLoader = std::make_unique<CMapLoader>();		// マップ読み込みインスタンス

	// テクスチャクラスをバインド
	pMapLoader->BindTextureLoader(sceneContext.pRenderContext->pTexture);
	auto hr = pMapLoader->Load("data/SCRIPT/system.ini");

	// プレイヤーカメラを設置してフォーカス
	CPlayerCamera *pCamPlayer = cameras.Add(CPlayerCamera::Create(CObject::FindAnyObjectByType<CPlayer>()));
	if (pCamPlayer != nullptr) cameras.SetFocus(pCamPlayer);

	// スクリーンエフェクト生成
	CScreenEffect::Create(DAMAGE_FLASH_COLOR, DAMAGE_FLASH_FRAME);

	// スコア表示生成
	CScore::Create(CServiceLocator::GetTexture()->Register(NUMBER_TEXTURE),
		SCORE_POS,
		SCORE_SIZE,
		SCORE_DIGIT);

	// アイテム生成器起動
	CMealManager::Create("data/SCRIPT/itemSetting.txt",
		CObject::FindAnyObjectByType<CPlayer>(),
		CObject::FindAnyObjectByType<CStage>(),
		GetRule(),
		&cameras,
		pCamPlayer,
		pCamField);

	// バックの食べ物出現
	CFoodBackground::Create();

	// バランスボール配置
	CSpring *pSpring = CSpring::Create(Vector3(500.0f, 0.0f, 300.0f), VECTOR3_UP, 0.5f, 100.0f);
	pSpring->SetParent(CObject::FindAnyObjectByType<CStage>()->GetMatrix());

	// BGM再生
	CServiceLocator::GetSound()->Play(CSound::LABEL::BGM_INGAME);
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CPool::Uninit(CGame *pGame)
{

}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CPool::Update(CGame *pGame, const ManagerContext::SceneContext &sceneContext)
{

}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CPool::Draw(CGame *pGame, const ManagerContext::SceneContext &sceneContext)
{

}