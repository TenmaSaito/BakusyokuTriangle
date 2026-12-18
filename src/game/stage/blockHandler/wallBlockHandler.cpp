//==================================================================================
//
// 壁設置ブロック処理クラスのソースファイル [wallBlockHandler.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/stage/blockHandler/wallBlockHandler.h"
#include "util/stringUtil.h"
#include "render/texture.h"
#include "game/stage/wall.h"
#include "game/lcd/lcdSideWall.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view WALL_BEGIN = "WALLSET";
	constexpr std::string_view WALL_END = "END_WALLSET";
	constexpr std::string_view SET_POS = "POS = ";						// 位置
	constexpr std::string_view SET_ROT = "ROT = ";						// 角度
	constexpr std::string_view SET_SIZE = "SIZE = ";					// サイズ
	constexpr std::string_view SET_BLOCK = "BLOCK = ";					// 次のアイテムの表示数
	constexpr std::string_view SET_TEXTURE = "TEXTURE_FILENAME = ";		// テクスチャのパス
	constexpr std::string_view LCD_WALL_TEXTURE = "data/TEXTURE/foods/rice.png";	// LCD側の壁のテクスチャ
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CWallBlockHandler::CWallBlockHandler(CTexture *pTexture, std::vector<IParentable*> &vpParentable) : m_pTexture(pTexture), m_vpParentable(vpParentable)
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CWallBlockHandler::~CWallBlockHandler()
{
}

//==================================================================================
// --- ブロック開始判定 ---
//==================================================================================
bool CWallBlockHandler::IsBegin(std::string_view cleanLine) const
{
	return cleanLine == WALL_BEGIN;
}

//==================================================================================
// --- ブロック終了判定 ---
//==================================================================================
bool CWallBlockHandler::IsEnd(std::string_view cleanLine) const
{
	return cleanLine == WALL_END;
}

//==================================================================================
// --- ブロック開始時の処理 ---
//==================================================================================
void CWallBlockHandler::OnBegin(void)
{ // 前のブロックで読み込んだ値をリセット
	m_sTexturePath.clear();
	m_pos = VECTOR3_NULL;
	m_rot = VECTOR3_NULL;
	m_size = VECTOR2_NULL;
	m_nBlock = 0;
}

//==================================================================================
// --- ブロック内の一行の読み込み処理 ---
//==================================================================================
void CWallBlockHandler::ReadLine(std::string_view cleanLine)
{
	if (auto value = StringUtil::GetValue(cleanLine, SET_POS))
	{ // 位置の情報だった場合、読み込み
		m_pos = StringUtil::ToVector3(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_ROT))
	{ // 角度の情報だった場合、読み込み
		m_rot = StringUtil::ToVector3(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_SIZE))
	{ // サイズの情報だった場合、読み込み
		m_size = StringUtil::ToVector2(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_BLOCK))
	{ // 次のアイテムの表示数の情報だった場合、読み込み
		m_nBlock = StringUtil::ToInt(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_TEXTURE))
	{ // テクスチャパス情報だった場合、読み込み
		m_sTexturePath = *value;
	}
}

//==================================================================================
// --- ブロック終了時の処理 ---
//==================================================================================
void CWallBlockHandler::OnEnd(void)
{ // 壁を設置
	CWall *pWall = CWall::Create(m_pos, m_rot, m_size);
	pWall->BindTexture(m_pTexture->Register(m_sTexturePath));

	// LCD側の壁を設置
	CLcdSideWall *pLcdWall = CLcdSideWall::Create(m_pos, m_rot, m_size, m_nBlock);
	pLcdWall->BindTexture(m_pTexture->Register(LCD_WALL_TEXTURE));

	// ステージを親にするオブジェクトとして追加
	m_vpParentable.push_back(pWall);
	m_vpParentable.push_back(pLcdWall);
}
