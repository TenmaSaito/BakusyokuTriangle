//==================================================================================
//
// アプリアイコン設置ブロック処理クラスのソースファイル [appIconBlockHandler.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/stage/blockHandler/appIconBlockHandler.h"
#include "util/stringUtil.h"
#include "render/texture.h"
#include "lcd/appIcon.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view APP_ICON_BEGIN = "APPICONSET";
	constexpr std::string_view APP_ICON_END = "END_APPICONSET";
	constexpr std::string_view SET_POS = "POS = ";						// 位置
	constexpr std::string_view SET_SIZE = "SIZE = ";					// サイズ
	constexpr std::string_view SET_CLICK_FRAME = "CLICK_FRAME = ";		// クリックするフレーム
	constexpr std::string_view SET_TEXTURE = "TEXTURE_FILENAME = ";		// テクスチャのパス
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CAppIconBlockHandler::CAppIconBlockHandler(CTexture *pTexture, std::vector<ClickInfo> &vClickInfo)
	: m_pTexture(pTexture), m_vClickInfo(vClickInfo)
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CAppIconBlockHandler::~CAppIconBlockHandler()
{
}

//==================================================================================
// --- ブロック開始判定 ---
//==================================================================================
bool CAppIconBlockHandler::IsBegin(std::string_view cleanLine) const
{
	return cleanLine == APP_ICON_BEGIN;
}

//==================================================================================
// --- ブロック終了判定 ---
//==================================================================================
bool CAppIconBlockHandler::IsEnd(std::string_view cleanLine) const
{
	return cleanLine == APP_ICON_END;
}

//==================================================================================
// --- ブロック開始時の処理 ---
//==================================================================================
void CAppIconBlockHandler::OnBegin(void)
{ // 前のブロックで読み込んだ値をリセット
	m_sTexturePath.clear();
	m_pos = VECTOR3_NULL;
	m_size = VECTOR2_NULL;
	m_nClickFrame = 0;
}

//==================================================================================
// --- ブロック内の一行の読み込み処理 ---
//==================================================================================
void CAppIconBlockHandler::ReadLine(std::string_view cleanLine)
{
	if (auto value = StringUtil::GetValue(cleanLine, SET_POS))
	{ // 位置の情報だった場合、読み込み
		m_pos = StringUtil::ToVector3(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_SIZE))
	{ // サイズの情報だった場合、読み込み
		m_size = StringUtil::ToVector2(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_CLICK_FRAME))
	{ // クリックするフレームの情報だった場合、読み込み
		m_nClickFrame = StringUtil::ToInt(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_TEXTURE))
	{ // テクスチャパス情報だった場合、読み込み
		m_sTexturePath = *value;
	}
}

//==================================================================================
// --- ブロック終了時の処理 ---
//==================================================================================
void CAppIconBlockHandler::OnEnd(void)
{ // アプリアイコンを設置
	CAppIcon *pAppIcon = CAppIcon::Create(m_pos, m_size);
	pAppIcon->BindTexture(m_pTexture->Register(m_sTexturePath));

	// クリックするフレームと組にして格納
	m_vClickInfo.push_back({ pAppIcon, m_nClickFrame });
}
