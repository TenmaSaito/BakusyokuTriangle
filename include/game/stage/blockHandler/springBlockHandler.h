//==================================================================================
//
// バネ設置ブロック処理クラスのヘッダーファイル [springBlockHandler.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _SPRING_BLOCK_HANDLER_H_		// インクルードガード
#define _SPRING_BLOCK_HANDLER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "core/scriptBlockHandler.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
struct IParentable;

//**********************************************************************************
// *** バネ設置ブロック処理クラス (SETSPRING ～ END_SETSPRING) ***
//**********************************************************************************
class CSpringBlockHandler : public IScriptBlockHandler
{
public:
	CSpringBlockHandler(std::vector<IParentable*> &vpParentable);
	~CSpringBlockHandler() override;

	bool IsBegin(std::string_view cleanLine) const override;
	bool IsEnd(std::string_view cleanLine) const override;

	void OnBegin(void) override;
	void ReadLine(std::string_view cleanLine) override;
	void OnEnd(void) override;

private:
	std::vector<IParentable*> &m_vpParentable;		// ステージを親にするオブジェクト

	Vector3 m_pos = VECTOR3_NULL;		// 位置
	Vector3 m_vec = VECTOR3_UP;			// 跳ねる向き
	float m_fPower = 0.0f;				// 跳ねる強さ
};
#endif
