//==================================================================================
//
// タイマー設置ブロック処理クラスのソースファイル [timerBlockHandler.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/stage/blockHandler/timerBlockHandler.h"
#include "util/stringUtil.h"
#include "render/texture.h"
#include "ui/timer.h"
#include "util/util.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view TIMER_BEGIN = "TIMERSET";
	constexpr std::string_view TIMER_END = "END_TIMERSET";
	constexpr std::string_view SET_POS = "POS = ";						// 位置
	constexpr std::string_view SET_SIZE = "SIZE = ";					// サイズ
	constexpr std::string_view SET_TIME = "TIME = ";					// 制限時間
	constexpr std::string_view SET_TEXTURE = "TEXTURE_FILENAME = ";		// テクスチャのパス
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CTimerBlockHandler::CTimerBlockHandler(CTexture *pTexture) : m_pTexture(pTexture)
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CTimerBlockHandler::~CTimerBlockHandler()
{
}

//==================================================================================
// --- ブロック開始判定 ---
//==================================================================================
bool CTimerBlockHandler::IsBegin(std::string_view cleanLine) const
{
	return cleanLine == TIMER_BEGIN;
}

//==================================================================================
// --- ブロック終了判定 ---
//==================================================================================
bool CTimerBlockHandler::IsEnd(std::string_view cleanLine) const
{
	return cleanLine == TIMER_END;
}

//==================================================================================
// --- ブロック開始時の処理 ---
//==================================================================================
void CTimerBlockHandler::OnBegin(void)
{ // 前のブロックで読み込んだ値をリセット
	m_sTexturePath.clear();
	m_pos = VECTOR3_NULL;
	m_size = VECTOR2_NULL;
	m_nTime = 0;
}

//==================================================================================
// --- ブロック内の一行の読み込み処理 ---
//==================================================================================
void CTimerBlockHandler::ReadLine(std::string_view cleanLine)
{
	if (auto value = StringUtil::GetValue(cleanLine, SET_POS))
	{ // 位置の情報だった場合、読み込み
		m_pos = StringUtil::ToVector3(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_SIZE))
	{ // サイズの情報だった場合、読み込み
		m_size = StringUtil::ToVector2(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_TIME))
	{ // 制限時間の情報だった場合、読み込み
		m_nTime = StringUtil::ToInt(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_TEXTURE))
	{ // テクスチャパス情報だった場合、読み込み
		m_sTexturePath = *value;
	}
}

//==================================================================================
// --- ブロック終了時の処理 ---
//==================================================================================
void CTimerBlockHandler::OnEnd(void)
{ // タイマーを設置
	CTimer::Create(m_pos, m_size, Util::GetNumInt(m_nTime), m_nTime, m_pTexture->Register(m_sTexturePath));
}
