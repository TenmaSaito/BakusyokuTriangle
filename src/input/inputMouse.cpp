//==================================================================================
// 
// マウスクラスのソースファイル [inputMouse.cpp]
// Author : TENMA SAITO
// Date   : 2026/5/15
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "input/inputMouse.h"
#include "core/serviceLocator.h"
#include "math/vec3math.h"

//**********************************************************************************
// *** マウスクラス ***
//**********************************************************************************

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CInputMouse::CInputMouse()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CInputMouse::~CInputMouse()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CInputMouse::Init(const HINSTANCE hInstance, const HWND hWnd)
{
	HRESULT hr = S_OK;			// 処理結果

	// 親クラスの初期化処理
	hr = CInput::Init(hInstance, hWnd);
	if (FAILED(hr))
	{ // 入力オブジェクトの生成失敗
		MessageBox(hWnd, "入力オブジェクトの生成に失敗しました！", "Failed", MB_ICONERROR);
		return E_FAIL;
	}

	// マウスデバイス作成
	hr = m_pInput->CreateDevice(GUID_SysMouse, &m_pDevice, NULL);
	if (FAILED(hr))
	{ // 入力デバイスの生成失敗
		MessageBox(hWnd, "マウスデバイスの生成に失敗しました！", "Failed", MB_ICONERROR);
		return E_FAIL;
	}

	// データフォーマットを設定
	hr = m_pDevice->SetDataFormat(&c_dfDIMouse2);
	if (FAILED(hr))
	{
		return E_FAIL;
	}

	// 協調モードを設定
	hr = m_pDevice->SetCooperativeLevel(hWnd, (DISCL_FOREGROUND | DISCL_NONEXCLUSIVE));
	if (FAILED(hr))
	{
		return E_FAIL;
	}

	// マウスへのアクセス権を獲得
	m_pDevice->Acquire();

	// 処理成功
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CInputMouse::Uninit(void)
{
	// 親クラスの終了処理
	CInput::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CInputMouse::Update(void)
{
	BYTE aMouseState[EnumUtil::ToIndex(KEY::MAX)];		// マウスの入力情報
	HRESULT hr = S_OK;				// 処理結果

	// 更新前に過去の入力情報(マウス)を保存
	m_PrevMouseState = m_CurrentMouseState;

	// 現在のマウスの入力情報を取得
	hr = m_pDevice->GetDeviceState(sizeof(DIMOUSESTATE2), &m_CurrentMouseState);
	if (SUCCEEDED(hr))
	{ // 取得成功
		// 傾きを取得
		m_aSlope[EnumUtil::ToIndex(SLOPE::LR)] = m_CurrentMouseState.lX;
		m_aSlope[EnumUtil::ToIndex(SLOPE::FB)] = m_CurrentMouseState.lY;
		m_aSlope[EnumUtil::ToIndex(SLOPE::WHEEL)] = m_CurrentMouseState.lZ;

		for (int nCntMouse = 0; nCntMouse < EnumUtil::ToUnderlying(KEY::MAX); nCntMouse++)
		{ // マウスの数分読み込み
			// 現在の情報を取得
			aMouseState[nCntMouse] = m_CurrentMouseState.rgbButtons[nCntMouse];

			// マウスのトリガー情報を取得
			m_aMouseStateTrigger[nCntMouse] = ((aMouseState[nCntMouse] ^ m_aMouseState[nCntMouse]) & aMouseState[nCntMouse]);
			
			// マウスのリリース情報を取得
			m_aMouseStateRelease[nCntMouse] = (m_aMouseState[nCntMouse] & (m_aMouseState[nCntMouse] ^ aMouseState[nCntMouse]));
			
			// マウスのプレス情報を取得
			m_aMouseState[nCntMouse] = aMouseState[nCntMouse];
		}
	}
	else
	{ // 取得失敗時
		// マウスへのアクセス権を取得
		m_pDevice->Acquire();
	}
}

//==================================================================================
// --- プレス判定処理 ---
//==================================================================================
bool CInputMouse::GetPress(const KEY key)
{ // プレス状態を返す
	return (m_aMouseState[EnumUtil::ToIndex(key)] & INPUT_PRESS_BIT) ? true : false;
}

//==================================================================================
// --- トリガー判定処理 ---
//==================================================================================
bool CInputMouse::GetTrigger(const KEY key)
{ // トリガー状態を返す
	return (m_aMouseStateTrigger[EnumUtil::ToIndex(key)] & INPUT_PRESS_BIT) ? true : false;
}

//==================================================================================
// --- リリース判定処理 ---
//==================================================================================
bool CInputMouse::GetRelease(const KEY key)
{ // リリース状態を返す
	return (m_aMouseStateRelease[EnumUtil::ToIndex(key)] & INPUT_PRESS_BIT) ? true : false;
}

//==================================================================================
// --- マウスの傾き取得処理 ---
//==================================================================================
LONG CInputMouse::GetMove(const SLOPE slope)
{
	return m_aSlope[EnumUtil::ToIndex(slope)];
}

//==================================================================================
// --- マウスのスクリーン座標取得処理 ---
//==================================================================================
Vector3 CInputMouse::GetPositionInScreen(void)
{
	POINT position = {};		// マウスの座標

	// マウスのスクリーン座標を取得
	if (GetCursorPos(&position) != TRUE)
	{ // 取得失敗
		// マウスへのアクセス権を取得
		m_pDevice->Acquire();
	}
	
	return Vector3(static_cast<float>(position.x), static_cast<float>(position.y), 0.0f);
}

//==================================================================================
// --- マウスのクライアント座標取得処理 ---
//==================================================================================
Vector3 CInputMouse::GetPositionInClient(void)
{
	HWND hWnd = CServiceLocator::GetWindowHandle();		// ウィンドウハンドルを取得
	RECT rectCurrent;	// スクリーンの大きさ
	POINT position;		// マウスの座標
	Vector3 posCursor;		// ウィンドウ上のマウス座標

	// マウスのスクリーン座標を取得
	if (GetCursorPos(&position) != TRUE)
	{ // 取得失敗
		// マウスへのアクセス権を取得
		m_pDevice->Acquire();
	}
	else
	{ // 取得成功
		// 取得した座標をウィンドウ内座標に変換
		ScreenToClient(hWnd, &position);
	}

	// 現在のウィンドウサイズを取得
	GetClientRect(hWnd, &rectCurrent);

	posCursor.x = SCREEN_WIDTH * ((float)position.x / (rectCurrent.right - rectCurrent.left));
	posCursor.y = SCREEN_HEIGHT * ((float)position.y / (rectCurrent.bottom - rectCurrent.top));

	// 座標を画面内に収める
	posCursor = Vec3::Clamp(posCursor, VECTOR3_NULL, Vector3(SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0.0f));

	return posCursor;
}