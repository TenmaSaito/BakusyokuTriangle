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

	void ChangeState(std::unique_ptr<State> pNext, Owner *pOwner);
	void Update(Owner *pOwner);

private:
	std::unique_ptr<State> m_pCurrentState;		// 現在のステートへのポインタ
};

//==================================================================================
// --- ステートの変更処理 ---
//==================================================================================
template<class Owner> void CStateMachine<Owner>::ChangeState(std::unique_ptr<State> pNext, Owner *pOwner)
{
	if (m_pCurrentState != nullptr)
	{ // もし、既にステートがセットされていた場合、終了
		m_pCurrentState->OnExit(pOwner);
		m_pCurrentState = nullptr;
	}

	// 新しいステートをセット
	m_pCurrentState = std::move(pNext);

	// 新しいステートを開始
	m_pCurrentState->OnEnter(pOwner);
}

//==================================================================================
// --- ステートの更新処理 ---
//==================================================================================
template<class Owner> void CStateMachine<Owner>::Update(Owner *pOwner)
{ // nullの時、スキップ
	if (m_pCurrentState == nullptr) return;

	// ステートがセットされていれば、更新
	m_pCurrentState->OnUpdate(pOwner);
}
#endif