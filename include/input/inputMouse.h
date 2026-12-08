//==================================================================================
// 
// マウスクラスのヘッダーファイル [inputMouse.h]
// Author : TENMA SAITO
// Date   : 2026/5/11
// 
//==================================================================================
#ifndef _INPUT_MOUSE_H_
#define _INPUT_MOUSE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "input/input.h"
#include "util/enumUtil.h"

//**********************************************************************************
// *** マウスクラス ***
//**********************************************************************************
class CInputMouse : public CInput
{
public:
	//******************************************************************************
	// *** マウスのボタンの種類 ***
	//******************************************************************************
	enum class KEY
	{
		LEFT = 0,		// 左クリック
		RIGHT,			// 右クリック
		WHEEL,			// 中クリック
		MAX
	};

	//******************************************************************************
	// *** マウスの傾きの種類 ***
	//******************************************************************************
	enum class SLOPE
	{
		LR = 0,		// 左右
		FB,			// 前後
		WHEEL,		// マウスホイール
		MAX
	};

	CInputMouse();
	~CInputMouse();

	HRESULT Init(const HINSTANCE hInstance, const HWND hWnd);
	void Uninit(void);
	void Update(void);
	bool GetPress(const KEY key);
	bool GetTrigger(const KEY key);
	bool GetRelease(const KEY key);
	LONG GetMove(const SLOPE slope);
	Vector3 GetPositionInScreen(void);
	Vector3 GetPositionInClient(void);

private:
	DIMOUSESTATE2 m_CurrentMouseState = {};		// マウスの入力情報
	DIMOUSESTATE2 m_PrevMouseState = {};		// マウスの過去の入力情報
	BYTE m_aMouseState[EnumUtil::ToIndex(KEY::MAX)] = {};			// マウスのプレス情報
	BYTE m_aMouseStateTrigger[EnumUtil::ToIndex(KEY::MAX)] = {};	// マウスのトリガー情報
	BYTE m_aMouseStateRelease[EnumUtil::ToIndex(KEY::MAX)] = {};	// マウスのリリース情報
	LONG m_aSlope[EnumUtil::ToIndex(SLOPE::MAX)] = {};				// マウスの傾きの情報
};
#endif
