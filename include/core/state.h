//==================================================================================
// 
// ステートクラスのヘッダーファイル [state.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _STATE_H_
#define _STATE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
template<class Owner> class CStateMachine;

//**********************************************************************************
// *** ステートクラス ***
//**********************************************************************************
template<class Owner> class IState
{
public:
	virtual ~IState() = default;
	virtual void OnEnter(Owner *pOwner) = 0;
	virtual void OnUpdate(Owner *pOwner) = 0;
	virtual void OnExit(Owner *pOwner) = 0;

private:
	void SetMachine(CStateMachine<Owner> *pMachine) { m_pMachine = pMachine; }
	void CallEnter(Owner *pOwner);
	void CallUpdate(Owner *pOwner);
	void CallExit(Owner *pOwner);

protected:
	friend CStateMachine<Owner>;
	CStateMachine<Owner> *m_pMachine = nullptr;		// このステートを管理しているステートマシン
};

//==================================================================================
// --- ステート開始呼び出し処理 ---
//==================================================================================
template<class Owner> void IState<Owner>::CallEnter(Owner *pOwner)
{ // null参照防止
	if (pOwner == nullptr || m_pMachine == nullptr) return;
	OnEnter(pOwner);
}

//==================================================================================
// --- ステート更新呼び出し処理 ---
//==================================================================================
template<class Owner> void IState<Owner>::CallUpdate(Owner *pOwner)
{ // null参照防止
	if (pOwner == nullptr || m_pMachine == nullptr) return;
	OnUpdate(pOwner);
}

//==================================================================================
// --- ステート終了呼び出し処理 ---
//==================================================================================
template<class Owner> void IState<Owner>::CallExit(Owner *pOwner)
{ // null参照防止
	if (pOwner == nullptr || m_pMachine == nullptr) return;
	OnExit(pOwner);
}
#endif