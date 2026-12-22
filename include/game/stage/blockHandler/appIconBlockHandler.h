//==================================================================================
//
// アプリアイコン設置ブロック処理クラスのヘッダーファイル [appIconBlockHandler.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _APP_ICON_BLOCK_HANDLER_H_		// インクルードガード
#define _APP_ICON_BLOCK_HANDLER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "core/scriptBlockHandler.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CTexture;
class CAppIcon;

//**********************************************************************************
// *** アプリアイコン設置ブロック処理クラス (APPICONSET ～ END_APPICONSET) ***
//**********************************************************************************
class CAppIconBlockHandler : public IScriptBlockHandler
{
public:
	// アイコンとクリックするフレームの組
	struct ClickInfo
	{
		CAppIcon *pAppIcon = nullptr;		// クリックするアイコン
		int nFrame = 0;						// クリックするフレーム
	};

	CAppIconBlockHandler(CTexture *pTexture, std::vector<ClickInfo> &vClickInfo);
	~CAppIconBlockHandler() override;

	bool IsBegin(std::string_view cleanLine) const override;
	bool IsEnd(std::string_view cleanLine) const override;

	void OnBegin(void) override;
	void ReadLine(std::string_view cleanLine) override;
	void OnEnd(void) override;

private:
	CTexture *m_pTexture = nullptr;		// テクスチャ管理クラス
	std::vector<ClickInfo> &m_vClickInfo;	// クリック情報の格納先

	std::string m_sTexturePath;			// テクスチャのパス
	Vector3 m_pos = VECTOR3_NULL;		// 位置
	Vector2 m_size = VECTOR2_NULL;		// サイズ
	int m_nClickFrame = 0;				// クリックするフレーム
};
#endif
