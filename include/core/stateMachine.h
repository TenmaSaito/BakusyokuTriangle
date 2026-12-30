//==================================================================================
// 
// ステートマシンクラスのヘッダーファイル [stateMachine.h]
// Author : TENMA SAITO
// Date   : 2026/9/16
// 
//==================================================================================
#ifndef _STATE_MACHINE_H_
#define _STATE_MACHINE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "core/state.h"

//**********************************************************************************
// *** ステートマシンクラス ***
//**********************************************************************************
template<class Owner> class CStateMachine
{
	using State = IState<Owner>;
public:
	CStateMachine() = default;
	~CStateMachine() = default;

	void ChangeState(std::unique_ptr<State> pNext);
	void Update(Owner *pOwner);
	void Exit(Owner *pOwner);

private:
	std::unique_ptr<State> m_pCurrentState;		// 現在のステートへのポインタ
	std::unique_ptr<State> m_pNextState;		// 次のステートへのポインタ
};

//==================================================================================
// --- ステートの変更処理 ---
//==================================================================================
template<class Owner> void CStateMachine<Owner>::ChangeState(std::unique_ptr<State> pNext)
{
	m_pNextState = std::move(pNext);
}

//==================================================================================
// --- ステートの更新処理 ---
//==================================================================================
template<class Owner> void CStateMachine<Owner>::Update(Owner *pOwner)
{ 
	if (m_pNextState != nullptr)
	{ // もし、次のステートがセットされていた場合、切り替え
		if (m_pCurrentState != nullptr) m_pCurrentState->CallExit(pOwner);	// 現在のステートを終了
		m_pCurrentState = std::move(m_pNextState);		// 新しいステートをセット
		m_pCurrentState->SetMachine(this);				// ステートマシンを設定
		m_pCurrentState->CallEnter(pOwner);				// 新しいステートを開始
		m_pNextState = nullptr;		// 次のステートをリセット
	}

	// ステートがセットされていれば、更新
	if (m_pCurrentState == nullptr) return;
	m_pCurrentState->CallUpdate(pOwner);
}

//==================================================================================
// --- ステートの終了処理 ---
//==================================================================================
template<class Owner> void CStateMachine<Owner>::Exit(Owner *pOwner)
{ // 予約中のステートを破棄
	m_pNextState.reset();

	if (m_pCurrentState != nullptr)
	{ // もし、ステートがセットされていた場合、終了
		m_pCurrentState->CallExit(pOwner);
		m_pCurrentState.reset();
	}
}
#endif