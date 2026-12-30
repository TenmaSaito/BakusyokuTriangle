//==================================================================================
// 
// キーボードクラスのソースファイル [inputKeyboard.cpp]
// Author : TENMA SAITO
// Date   : 2026/5/15
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "input/inputKeyboard.h"

//**********************************************************************************
// *** キーボードクラス ***
//**********************************************************************************
//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CInputKeyboard::CInputKeyboard()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CInputKeyboard::~CInputKeyboard()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CInputKeyboard::Init(const HINSTANCE hInstance, const HWND hWnd)
{
	HRESULT hr = S_OK;			// 処理結果

	// 親クラスの初期化処理
	hr = CInput::Init(hInstance, hWnd);
	if (FAILED(hr))
	{ // 入力オブジェクトの生成失敗
		MessageBox(hWnd, "入力オブジェクトの生成に失敗しました！", "Failed", MB_ICONERROR);
		return E_FAIL;
	}

	// キーボードデバイス作成
	hr = m_pInput->CreateDevice(GUID_SysKeyboard, &m_pDevice, NULL);
	if (FAILED(hr))
	{ // 入力デバイスの生成失敗
		MessageBox(hWnd, "キーボードデバイスの生成に失敗しました！", "Failed", MB_ICONERROR);
		return E_FAIL;
	}

	// データフォーマットを設定
	hr = m_pDevice->SetDataFormat(&c_dfDIKeyboard);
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

	// キーボードへのアクセス権を獲得
	m_pDevice->Acquire();

	// 処理成功
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CInputKeyboard::Uninit(void)
{
	// 親クラスの終了処理
	CInput::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CInputKeyboard::Update(void)
{
	BYTE aKeyState[NUM_KEY_MAX];		// キーボードの入力情報
	HRESULT hr = S_OK;					// 処理結果
	int nCntKey;

	// 入力デバイスからデータを取得
	hr = m_pDevice->GetDeviceState(sizeof(aKeyState), &aKeyState[0]);
	if (SUCCEEDED(hr))
	{
		for (nCntKey = 0; nCntKey < NUM_KEY_MAX; nCntKey++)
		{ // キーボード数分読み取り
			// キーボードのリリース情報を保存
			m_aKeyStateRelease[nCntKey] = (m_aKeyState[nCntKey] & (m_aKeyState[nCntKey] ^ aKeyState[nCntKey]));

			// キーボードのトリガー情報を保存
			m_aKeyStateTrigger[nCntKey] = ((aKeyState[nCntKey] ^ m_aKeyState[nCntKey]) & aKeyState[nCntKey]);
			if (m_aKeyState[nCntKey] != aKeyState[nCntKey])
			{ // 以前の状態と異なる場合は、リピートカウントリセット
				m_nKeyStateRepeat[nCntKey] = 0;
			}

			// キーボードのプレス情報を保存
			m_aKeyState[nCntKey] = aKeyState[nCntKey];
		}
	}
	else
	{ // データ取得失敗時
		// キーボードへのアクセス権を取得
		m_pDevice->Acquire();
	}
}

//==================================================================================
// --- プレス判定処理 ---
//==================================================================================
bool CInputKeyboard::GetPress(const int nKey)
{ // プレス状態を返す
	return (m_aKeyState[nKey] & INPUT_PRESS_BIT) ? true : false;
}

//==================================================================================
// --- トリガー判定処理 ---
//==================================================================================
bool CInputKeyboard::GetTrigger(const int nKey)
{ // トリガー状態を返す
	return (m_aKeyStateTrigger[nKey] & INPUT_PRESS_BIT) ? true : false;
}

//==================================================================================
// --- リリース判定処理 ---
//==================================================================================
bool CInputKeyboard::GetRelease(const int nKey)
{ // リリース状態を返す
	return (m_aKeyStateRelease[nKey] & INPUT_PRESS_BIT) ? true : false;
}

//==================================================================================
// --- リピート判定処理 ---
//==================================================================================
bool CInputKeyboard::GetRepeat(const int nKey, const int nWaitPress, const int nInterval)
{
	// リピートカウントを増加
	m_nKeyStateRepeat[nKey]++;
	if (m_nKeyStateRepeat[nKey] < nWaitPress)
	{ // リピートカウントが移行待機時間内なら、トリガーの判定を返す
		return (m_aKeyStateTrigger[nKey] & INPUT_PRESS_BIT) ? true : false;
	}
	else
	{ // リピートカウントがプレスへの移行待機時間を超えたなら
		if (m_nKeyStateRepeat[nKey] % nInterval == 0)
		{ // インターバル分時間が経ったら、プレスの判定を返す
			return (m_aKeyState[nKey] & INPUT_PRESS_BIT) ? true : false;
		}
		else
		{ // インターバル中なら失敗
			return false;
		}
	}
}
