//==================================================================================
// 
// Xファイル管理クラスのヘッダーファイル [xfile.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _XFILE_H_		// インクルードガード
#define _XFILE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "core/resourceable.h"
#include "core/singleton.h"
#include "render/xInfo.h"

//**********************************************************************************
// *** Xファイルクラス ***
//**********************************************************************************
class CXFile : public ITypedResourceable<CXInfo>, public ISingleton<CXFile>
{
	friend ISingleton<CXFile>;

public:
	~CXFile();

	void Load(void) override;
	void Unload(void) override;
	UINT PreRegister(std::string_view path) override;
	CXInfo *GetAddress(const UINT uIdx) override;

private:
	CXFile();

	UINT RegisterImpl(std::string_view path) override;
	UINT IsAlreadyRegister(std::string_view path);
	UINT Load(std::string_view path);

	std::vector<std::string> m_vsPathPreLoad;		// 読み込み予定のモデルパス
	std::vector<CXInfo> m_vXInfo;			// XInfoの配列
};
#endif
