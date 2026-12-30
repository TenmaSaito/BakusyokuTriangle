//==================================================================================
// 
// キーボードクラスのヘッダーファイル [inputKeyboard.h]
// Author : TENMA SAITO
// Date   : 2026/5/11
// 
//==================================================================================
#ifndef _INPUT_KEYBOARD_H_
#define _INPUT_KEYBOARD_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "input/input.h"

//**********************************************************************************
// *** キーボードクラス ***
//**********************************************************************************
class CInputKeyboard : public CInput
{
public:
	CInputKeyboard();
	~CInputKeyboard();

	HRESULT Init(const HINSTANCE hInstance, const HWND hWnd);
	void Uninit(void);
	void Update(void);
	bool GetPress(const int nKey);
	bool GetTrigger(const int nKey);
	bool GetRelease(const int nKey);
	bool GetRepeat(const int nKey,
		const int nWaitPress = INPUT_DEFAULT_WAIT_PRESS, 
		const int nInterval = INPUT_DEFAULT_INTERVAL);

private:
	static constexpr int NUM_KEY_MAX = 256;				// キーボードのキー数
	static constexpr int INPUT_DEFAULT_WAIT_PRESS = 60;	// リピートの連続入力までの待機時間
	static constexpr int INPUT_DEFAULT_INTERVAL = 30;		// リピートの連続入力の間隔

	BYTE m_aKeyState[NUM_KEY_MAX] = {};				// キーボードのプレス情報
	BYTE m_aKeyStateTrigger[NUM_KEY_MAX] = {};		// キーボードのトリガー情報
	BYTE m_aKeyStateRelease[NUM_KEY_MAX] = {};		// キーボードのリリース情報
	int m_nKeyStateRepeat[NUM_KEY_MAX] = {};		// キーボードのリピート情報
};
#endif
