//==================================================================================
//
// スコア設置ブロック処理クラスのヘッダーファイル [scoreBlockHandler.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _SCORE_BLOCK_HANDLER_H_		// インクルードガード
#define _SCORE_BLOCK_HANDLER_H_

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
// *** スコア設置ブロック処理クラス (SCORESET ～ END_SCORESET) ***
//**********************************************************************************
class CScoreBlockHandler : public IScriptBlockHandler
{
public:
	CScoreBlockHandler(CTexture *pTexture);
	~CScoreBlockHandler() override;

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
	int m_nDigit = 0;					// 桁数
};
#endif
