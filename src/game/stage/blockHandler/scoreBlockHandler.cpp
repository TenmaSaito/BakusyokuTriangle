//==================================================================================
//
// スコア設置ブロック処理クラスのソースファイル [scoreBlockHandler.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/stage/blockHandler/scoreBlockHandler.h"
#include "util/stringUtil.h"
#include "render/texture.h"
#include "ui/score.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view SCORE_BEGIN = "SCORESET";
	constexpr std::string_view SCORE_END = "END_SCORESET";
	constexpr std::string_view SET_POS = "POS = ";						// 位置
	constexpr std::string_view SET_SIZE = "SIZE = ";					// サイズ
	constexpr std::string_view SET_DIGIT = "DIGIT = ";					// 桁数
	constexpr std::string_view SET_TEXTURE = "TEXTURE_FILENAME = ";		// テクスチャのパス
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CScoreBlockHandler::CScoreBlockHandler(CTexture *pTexture) : m_pTexture(pTexture)
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CScoreBlockHandler::~CScoreBlockHandler()
{
}

//==================================================================================
// --- ブロック開始判定 ---
//==================================================================================
bool CScoreBlockHandler::IsBegin(std::string_view cleanLine) const
{
	return cleanLine == SCORE_BEGIN;
}

//==================================================================================
// --- ブロック終了判定 ---
//==================================================================================
bool CScoreBlockHandler::IsEnd(std::string_view cleanLine) const
{
	return cleanLine == SCORE_END;
}

//==================================================================================
// --- ブロック開始時の処理 ---
//==================================================================================
void CScoreBlockHandler::OnBegin(void)
{ // 前のブロックで読み込んだ値をリセット
	m_sTexturePath.clear();
	m_pos = VECTOR3_NULL;
	m_size = VECTOR2_NULL;
	m_nDigit = 0;
}

//==================================================================================
// --- ブロック内の一行の読み込み処理 ---
//==================================================================================
void CScoreBlockHandler::ReadLine(std::string_view cleanLine)
{
	if (auto value = StringUtil::GetValue(cleanLine, SET_POS))
	{ // 位置の情報だった場合、読み込み
		m_pos = StringUtil::ToVector3(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_SIZE))
	{ // サイズの情報だった場合、読み込み
		m_size = StringUtil::ToVector2(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_DIGIT))
	{ // 桁数の情報だった場合、読み込み
		m_nDigit = StringUtil::ToInt(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_TEXTURE))
	{ // テクスチャパス情報だった場合、読み込み
		m_sTexturePath = *value;
	}
}

//==================================================================================
// --- ブロック終了時の処理 ---
//==================================================================================
void CScoreBlockHandler::OnEnd(void)
{ // スコアを設置
	CScore::Create(m_pTexture->Register(m_sTexturePath), m_pos, m_size, m_nDigit);
}
