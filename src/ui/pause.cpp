//==================================================================================
// 
// ポーズ画面クラスのソースファイル [pause.cpp]
// Author : TENMA SAITO
// Date   : 2026/9/3
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "ui/pause.h"
#include "render/texture.h"
#include "object/2d/polygon2D.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "sound/sound.h"
#include "input/inputKeyboard.h"
#include "input/inputMouse.h"
#include "input/joypad.h"
#include "util/enumUtil.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
const Vector2 DEFAULT_SIZE = Vector2(200.0f, 200.0f);		// メニューの基本サイズ
constexpr float MENU_SCALE_MAGNI = 1.5f;			// カーソルと当たった時のサイズ拡大倍率
const Color BACK_COLOR = Color(0.0f, 0.0f, 0.0f, 0.5f);	// ポーズ中の背景ポリゴンの色

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view c_asPausePath[EnumUtil::ToIndex(CPause::TYPE::MAX)] =
	{ // ポーズ画面の各メニューのテクスチャパス
		"data/TEXTURE/pause/continue.png",		// 続行
		"data/TEXTURE/pause/restart.png",		// やり直し
		"data/TEXTURE/pause/exit.png",			// 終了
	};

	const Vector3 c_aPosMenu[EnumUtil::ToIndex(CPause::TYPE::MAX)] =
	{ // ポーズ画面の各メニューのポリゴンの座標
		Vector3(240.0f, 320.0f, 0.0f),
		Vector3(640.0f, 320.0f, 0.0f),
		Vector3(1040.0f, 320.0f, 0.0f),
	};
	constexpr int STICK_REPEAT_WAIT = 5;		// スティックのリピート入力の待機時間
	constexpr int STICK_REPEAT_INTERVAL = 15;	// スティックのリピート入力の間隔
}

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CPause *CPause::Create(void)
{
	CPause *pPause = new CPause;		// 生成したポーズへのポインタ
	if (pPause != nullptr)
	{ // 生成されていれば初期化
		pPause->Init();
	}

	return pPause;
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CPause::CPause()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CPause::~CPause()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CPause::Init(void)
{
	CTexture *pTexture = CServiceLocator::GetTexture();		// テクスチャ管理オブジェクトへのポインタ

	for (int nCntPoly = 0; nCntPoly < EnumUtil::ToUnderlying(TYPE::MAX); nCntPoly++)
	{ // 各テクスチャを読み込み
		// 各メニューのポリゴンを作成
		m_apMenu[nCntPoly].reset(CPolygon2D::Create(c_aPosMenu[nCntPoly], VECTOR3_NULL, DEFAULT_SIZE));

		// テクスチャを紐づけ
		m_apMenu[nCntPoly]->BindTexture(pTexture->Register(c_asPausePath[nCntPoly]));
	}

	// 背景ポリゴンを生成
	m_pBack.reset(CPolygon2D::Create(SCREEN_MIDDLE, VECTOR3_NULL, SCREEN_SIZE));
	m_pBack->SetColor(BACK_COLOR);

	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CPause::Uninit(void)
{
	if (m_pBack != nullptr)
	{ // ポリゴンを破棄 (nullならスキップ)
		m_pBack->Uninit();
		m_pBack.reset();
	}

	for (auto &pPoly : m_apMenu)
	{ // ポリゴンを破棄 (nullならスキップ)
		if (pPoly == nullptr) continue;

		pPoly->Uninit();
		pPoly.reset();
	}
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CPause::Update(void)
{ 
	CManager *pManager = CManager::GetInstance();		// マネージャへのポインタ

	// 描画フラグが立っていない、もしくは既にモード移行が始まっているならスキップ
	if (m_bDisp != true || pManager->IsTransition() == true) return;

	// 入力関連の更新
	UpdateInput();

	for (int nCntType = 0; nCntType < EnumUtil::ToUnderlying(TYPE::MAX); nCntType++)
	{ // タイプ分繰り返し
		if (nCntType == EnumUtil::ToUnderlying(m_type))
		{ // 選択中なら、サイズを拡大
			m_apMenu[nCntType]->SetSize(DEFAULT_SIZE * MENU_SCALE_MAGNI);
		}
		else
		{ // 選択中でなければ、サイズを戻す
			m_apMenu[nCntType]->SetSize(DEFAULT_SIZE);
		}
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CPause::Draw(void)
{ // 描画フラグが降りている場合、スキップ
	if (m_bDisp != true || m_bDebugDisp != true) return;

	// 背景ポリゴンを先に描画
	if(m_pBack != nullptr) m_pBack->Draw();

	for (auto &pPoly : m_apMenu)
	{ // ポリゴンを描画 (nullならスキップ)
		if (pPoly == nullptr) continue;

		pPoly->Draw();
	}
}

//==================================================================================
// --- 描画フラグ設定処理 ---
//==================================================================================
void CPause::SetDisp(const bool bDisp)
{
	m_bDisp = bDisp;
	if (m_bDisp == false) m_type = CPause::TYPE::CONTINUE;
}

//==================================================================================
// --- 入力関連の更新処理 ---
//==================================================================================
void CPause::UpdateInput(void)
{
	CInputKeyboard *pKeyboard = CServiceLocator::GetInputKeyboard();		// キーボードへのポインタ
	CInputMouse *pMouse = CServiceLocator::GetInputMouse();				// マウスへのポインタ
	CJoypad *pJoypad = CServiceLocator::GetJoypad();						// ジョイパッドへのポインタ
	CSound *pSound = CServiceLocator::GetSound();				// サウンドへのポインタ
	Vector3 mousePos = pMouse->GetPositionInClient();	// マウス座標

	// タイプが範囲外になった場合、アサーション
	assert(IsValid(m_type));

	if (pKeyboard->GetTrigger(DIK_D)
		|| pJoypad->GetTrigger(CJoypad::KEY::RIGHT)
		|| pJoypad->GetStickRepeat(CJoypad::STICK::LEFT_RIGHT, 
			JOYPAD_DEFAULT_STICK_RANGE,
			STICK_REPEAT_WAIT,
			STICK_REPEAT_INTERVAL))
	{ // ユーザーが右入力をした際、タイプを進める
		m_type = EnumUtil::AddEnum(m_type, 1);
		if (m_type >= TYPE::MAX) m_type = TYPE::CONTINUE;
		pSound->Play(CSound::LABEL::SE_UI_SELECT);
	}
	else if (pKeyboard->GetTrigger(DIK_A)
		|| pJoypad->GetTrigger(CJoypad::KEY::LEFT)
		|| pJoypad->GetStickRepeat(CJoypad::STICK::LEFT_LEFT,
			JOYPAD_DEFAULT_STICK_RANGE,
			STICK_REPEAT_WAIT,
			STICK_REPEAT_INTERVAL))
	{ // ユーザーが左入力をした際、タイプを戻す
		m_type = EnumUtil::AddEnum(m_type, -1);
		if (m_type < TYPE::CONTINUE) m_type = TYPE::EXIT;
		pSound->Play(CSound::LABEL::SE_UI_SELECT);
	}
	else if (pKeyboard->GetTrigger(DIK_RETURN)
		|| pJoypad->GetTrigger(CJoypad::KEY::A)
		|| (pMouse->GetTrigger(CInputMouse::KEY::LEFT) && m_apMenu[EnumUtil::ToIndex(m_type)]->Collision(mousePos)))
	{ // ユーザーが決定ボタンを押したとき (Enter || A || 左クリック)、今のタイプで処理実行
		ActionType();
	}
}

//==================================================================================
// --- タイプ別処理 ---
//==================================================================================
void CPause::ActionType(void)
{ // 現在のタイプの処理を実行
	ExecuteType(m_type);
}

//==================================================================================
// --- 指定タイプの処理実行 ---
//==================================================================================
void CPause::ExecuteType(const TYPE type)
{
	CManager *pManager = CManager::GetInstance();			// マネージャへのポインタ

	// 指定されたタイプで処理を分ける
	switch (type)
	{
	case TYPE::CONTINUE:		// ゲーム再開 (ポーズ解除)
		m_bDisp = false;	// 描画フラグを下ろす
		break;

	case TYPE::RESTART:		// リスタート (現在のシーン読み込み直し)
		pManager->SetTransition(pManager->GetMode());
		CServiceLocator::GetSound()->Play(CSound::LABEL::SE_BITE);
		break;

	case TYPE::EXIT:			// タイトルへ戻る
		pManager->SetTransition(CScene::MODE::TITLE);
		CServiceLocator::GetSound()->Play(CSound::LABEL::SE_BITE);
		break;

	default:
		break;
	}
}

//==================================================================================
// --- 選択肢ポリゴンの取得処理 ---
//==================================================================================
const CPolygon2D *CPause::GetMenu(const TYPE type) const
{ // 範囲外ならnullを返す
	if (!IsValid(type)) return nullptr;

	return m_apMenu[EnumUtil::ToIndex(type)].get();
}