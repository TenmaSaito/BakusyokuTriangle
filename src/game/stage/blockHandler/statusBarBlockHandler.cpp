//==================================================================================
//
// ステータスバー設置ブロック処理クラスのソースファイル [statusBarBlockHandler.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/stage/blockHandler/statusBarBlockHandler.h"
#include "util/stringUtil.h"
#include "render/texture.h"
#include "lcd/statusBar.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view STATUS_BAR_BEGIN = "STATUSBARSET";
	constexpr std::string_view STATUS_BAR_END = "END_STATUSBARSET";
	constexpr std::string_view SET_POS = "POS = ";						// 位置
	constexpr std::string_view SET_SIZE = "SIZE = ";					// サイズ
	constexpr std::string_view SET_TEXTURE = "TEXTURE_FILENAME = ";		// テクスチャのパス
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CStatusBarBlockHandler::CStatusBarBlockHandler(CTexture *pTexture) : m_pTexture(pTexture)
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CStatusBarBlockHandler::~CStatusBarBlockHandler()
{
}

//==================================================================================
// --- ブロック開始判定 ---
//==================================================================================
bool CStatusBarBlockHandler::IsBegin(std::string_view cleanLine) const
{
	return cleanLine == STATUS_BAR_BEGIN;
}

//==================================================================================
// --- ブロック終了判定 ---
//==================================================================================
bool CStatusBarBlockHandler::IsEnd(std::string_view cleanLine) const
{
	return cleanLine == STATUS_BAR_END;
}

//==================================================================================
// --- ブロック開始時の処理 ---
//==================================================================================
void CStatusBarBlockHandler::OnBegin(void)
{ // 前のブロックで読み込んだ値をリセット
	m_sTexturePath.clear();
	m_pos = VECTOR3_NULL;
	m_size = VECTOR2_NULL;
}

//==================================================================================
// --- ブロック内の一行の読み込み処理 ---
//==================================================================================
void CStatusBarBlockHandler::ReadLine(std::string_view cleanLine)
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
void CStatusBarBlockHandler::OnEnd(void)
{ // ステータスバーを設置
	CStatusBar::Create(m_pos, m_size)->BindTexture(m_pTexture->Register(m_sTexturePath));
}
