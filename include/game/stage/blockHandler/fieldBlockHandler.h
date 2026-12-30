//==================================================================================
//
// 床設置ブロック処理クラスのヘッダーファイル [fieldBlockHandler.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _FIELD_BLOCK_HANDLER_H_		// インクルードガード
#define _FIELD_BLOCK_HANDLER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "core/scriptBlockHandler.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CStage;

//**********************************************************************************
// *** 床設置ブロック処理クラス (FIELDSET ～ END_FIELDSET) ***
//**********************************************************************************
class CFieldBlockHandler : public IScriptBlockHandler
{
public:
	CFieldBlockHandler(CStage *&pStage);
	~CFieldBlockHandler() override;

	bool IsBegin(std::string_view cleanLine) const override;
	bool IsEnd(std::string_view cleanLine) const override;

	void OnBegin(void) override;
	void ReadLine(std::string_view cleanLine) override;
	void OnEnd(void) override;

private:
	CStage *&m_pStage;					// 設置したステージの受け取り先

	std::string m_sTexturePath;			// テクスチャのパス
	Vector3 m_pos = VECTOR3_NULL;		// 位置
	Vector2 m_size = VECTOR2_NULL;		// サイズ
};
#endif
