//==================================================================================
//
// タイマー設置ブロック処理クラスのヘッダーファイル [timerBlockHandler.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _TIMER_BLOCK_HANDLER_H_		// インクルードガード
#define _TIMER_BLOCK_HANDLER_H_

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
// *** タイマー設置ブロック処理クラス (TIMERSET ～ END_TIMERSET) ***
//**********************************************************************************
class CTimerBlockHandler : public IScriptBlockHandler
{
public:
	CTimerBlockHandler(CTexture *pTexture);
	~CTimerBlockHandler() override;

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
	int m_nTime = 0;					// 制限時間
};
#endif
