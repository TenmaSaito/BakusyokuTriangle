//==================================================================================
//
// プレイヤー設置ブロック処理クラスのヘッダーファイル [playerBlockHandler.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _PLAYER_BLOCK_HANDLER_H_		// インクルードガード
#define _PLAYER_BLOCK_HANDLER_H_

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
// *** プレイヤー設置ブロック処理クラス (PLAYERSET ～ END_PLAYERSET) ***
//**********************************************************************************
class CPlayerBlockHandler : public IScriptBlockHandler
{
public:
	CPlayerBlockHandler(std::vector<IParentable*> &vpParentable);
	~CPlayerBlockHandler() override;

	bool IsBegin(std::string_view cleanLine) const override;
	bool IsEnd(std::string_view cleanLine) const override;

	void OnBegin(void) override;
	void ReadLine(std::string_view cleanLine) override;
	void OnEnd(void) override;

private:
	std::vector<IParentable*> &m_vpParentable;		// ステージを親にするオブジェクト

	std::string m_sModelPath;			// モデルのパス
	Vector3 m_pos = VECTOR3_NULL;		// 位置
	float m_fRadius = 0.0f;				// 当たり判定の半径
};
#endif
