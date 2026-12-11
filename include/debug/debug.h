//==================================================================================
// 
// デバッグ処理用クラスのヘッダーファイル [debug.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _DEBUG_H_
#define _DEBUG_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "core/serviceLocator.h"
#include "debug/debugproc.h"
#include <format>
#include <iostream>
#include <vector>

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
namespace ManagerContext { struct RenderContext; }

//**********************************************************************************
// *** デバッグ用クラス ***
//**********************************************************************************
class IDebugEntry
{
public:
	IDebugEntry();
	virtual ~IDebugEntry();
	IDebugEntry(const IDebugEntry&) = delete;
	IDebugEntry &operator=(const IDebugEntry&) = delete;

	// 内部でDebug専用更新処理を記述
	virtual void Update(const ManagerContext::RenderContext &context) = 0;
};

//**********************************************************************************
// *** デバッグ用クラス ***
//**********************************************************************************
class CDebug
{
public:
	CDebug() = default;
	~CDebug() = default;

	static void SetEnableConsole(bool bEnable);

	static void Register(IDebugEntry *pEntry);
	static void UnRegister(IDebugEntry *pEntry);
	static void Update(const ManagerContext::RenderContext &context);

	template<class... Args> static void LogToProc(std::_Fmt_string<Args...> format, Args&& ...args)
	{
		CServiceLocator::GetDebugProc()->Print(format, std::forward<Args>(args)...);
	}

	template<class... Args> static void LogToConsole(std::_Fmt_string<Args...> format, Args&& ...args)
	{
		std::cout << std::format(format, std::forward<Args>(args)...);
	}

private:
	static std::vector<IDebugEntry*> m_vpEntry;
	static FILE *m_pOutStream;
};
#endif
