//==================================================================================
//
// ステータスバー設置ブロック処理クラスのヘッダーファイル [statusBarBlockHandler.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _STATUS_BAR_BLOCK_HANDLER_H_		// インクルードガード
#define _STATUS_BAR_BLOCK_HANDLER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "core/scriptBlockHandler.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CTexture;

//**********************************************************************************
// *** ステータスバー設置ブロック処理クラス (STATUSBARSET ～ END_STATUSBARSET) ***
//**********************************************************************************
class CStatusBarBlockHandler : public IScriptBlockHandler
{
public:
	CStatusBarBlockHandler(CTexture *pTexture);
	~CStatusBarBlockHandler() override;

	bool IsBegin(std::string_view cleanLine) const override;
	bool IsEnd(std::string_view cleanLine) const override;

	void OnBegin(void) override;
	void ReadLine(std::string_view cleanLine) override;
	void OnEnd(void) override;

private:
	CTexture *m_pTexture = nullptr;		// テクスチャ管理クラス

	std::string m_sTexturePath;			// テクスチャのパス
	Vector3 m_pos = VECTOR3_NULL;		// 位置
	Vector2 m_size = VECTOR2_NULL;		// サイズ
};
#endif
