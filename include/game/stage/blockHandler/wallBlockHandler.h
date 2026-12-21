//==================================================================================
//
// 壁設置ブロック処理クラスのヘッダーファイル [wallBlockHandler.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _WALL_BLOCK_HANDLER_H_		// インクルードガード
#define _WALL_BLOCK_HANDLER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "core/scriptBlockHandler.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CTexture;
struct IParentable;

//**********************************************************************************
// *** 壁設置ブロック処理クラス (WALLSET ～ END_WALLSET) ***
//**********************************************************************************
class CWallBlockHandler : public IScriptBlockHandler
{
public:
	CWallBlockHandler(CTexture *pTexture, std::vector<IParentable*> &vpParentable);
	~CWallBlockHandler() override;

	bool IsBegin(std::string_view cleanLine) const override;
	bool IsEnd(std::string_view cleanLine) const override;

	void OnBegin(void) override;
	void ReadLine(std::string_view cleanLine) override;
	void OnEnd(void) override;

private:
	CTexture *m_pTexture = nullptr;					// テクスチャ管理クラス
	std::vector<IParentable*> &m_vpParentable;		// ステージを親にするオブジェクト

	std::string m_sTexturePath;			// テクスチャのパス
	Vector3 m_pos = VECTOR3_NULL;		// 位置
	Vector3 m_rot = VECTOR3_NULL;		// 角度
	Vector2 m_size = VECTOR2_NULL;		// サイズ
	int m_nBlock = 0;					// 次のアイテムの表示数
};
#endif
