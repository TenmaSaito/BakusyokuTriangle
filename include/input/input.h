//==================================================================================
// 
// 入力クラスのヘッダーファイル [input.h]
// Author : TENMA SAITO
// Date   : 2026/5/11
// 
//==================================================================================
#ifndef _INPUT_H_
#define _INPUT_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"

//**********************************************************************************
// *** 入力クラス ***
//**********************************************************************************
class CInput
{
public:
	CInput();
	virtual ~CInput();

	virtual HRESULT Init(const HINSTANCE hInstance, const HWND hWnd);
	virtual void Uninit(void);
	virtual void Update(void) = 0;

protected:
	inline static LPDIRECTINPUT8 m_pInput = nullptr;		// 入力オブジェクト
	static constexpr BYTE INPUT_PRESS_BIT = 0x80;				// 押されている状態を表すビット

	LPDIRECTINPUTDEVICE8 m_pDevice = nullptr;				// 入力デバイス
};
#endif
