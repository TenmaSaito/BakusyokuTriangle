//==================================================================================
//
// LCDオブジェクト設置ブロック処理クラスのソースファイル [lcdObjectBlockHandler.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/stage/blockHandler/lcdObjectBlockHandler.h"
#include "util/stringUtil.h"
#include "render/texture.h"
#include "object/2d/object2DLcd.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view LCD_OBJECT_BEGIN = "LCDOBJECTSET";
	constexpr std::string_view LCD_OBJECT_END = "END_LCDOBJECTSET";
	constexpr std::string_view SET_POS = "POS = ";						// 位置
	constexpr std::string_view SET_SIZE = "SIZE = ";					// サイズ
	constexpr std::string_view SET_TEXTURE = "TEXTURE_FILENAME = ";		// テクスチャのパス
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CLcdObjectBlockHandler::CLcdObjectBlockHandler(CTexture *pTexture) : m_pTexture(pTexture)
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CLcdObjectBlockHandler::~CLcdObjectBlockHandler()
{
}

//==================================================================================
// --- ブロック開始判定 ---
//==================================================================================
bool CLcdObjectBlockHandler::IsBegin(std::string_view cleanLine) const
{
	return cleanLine == LCD_OBJECT_BEGIN;
}

//==================================================================================
// --- ブロック終了判定 ---
//==================================================================================
bool CLcdObjectBlockHandler::IsEnd(std::string_view cleanLine) const
{
	return cleanLine == LCD_OBJECT_END;
}

//==================================================================================
// --- ブロック開始時の処理 ---
//==================================================================================
void CLcdObjectBlockHandler::OnBegin(void)
{ // 前のブロックで読み込んだ値をリセット
	m_sTexturePath.clear();
	m_pos = VECTOR3_NULL;
	m_size = VECTOR2_NULL;
}

//==================================================================================
// --- ブロック内の一行の読み込み処理 ---
//==================================================================================
void CLcdObjectBlockHandler::ReadLine(std::string_view cleanLine)
{
	if (auto value = StringUtil::GetValue(cleanLine, SET_POS))
	{ // 位置の情報だった場合、読み込み
		m_pos = StringUtil::ToVector3(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_SIZE))
	{ // サイズの情報だった場合、読み込み
		m_size = StringUtil::ToVector2(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_TEXTURE))
	{ // テクスチャパス情報だった場合、読み込み
		m_sTexturePath = *value;
	}
}

//==================================================================================
// --- ブロック終了時の処理 ---
//==================================================================================
void CLcdObjectBlockHandler::OnEnd(void)
{ // LCDに描画する2Dオブジェクトを設置
	CObject2DLcd::Create(m_pos, m_size)->BindTexture(m_pTexture->Register(m_sTexturePath));
}
