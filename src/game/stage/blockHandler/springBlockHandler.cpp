//==================================================================================
//
// バネ設置ブロック処理クラスのソースファイル [springBlockHandler.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/stage/blockHandler/springBlockHandler.h"
#include "util/stringUtil.h"
#include "game/spring.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view SPRING_BEGIN = "SETSPRING";
	constexpr std::string_view SPRING_END = "END_SETSPRING";
	constexpr std::string_view SET_POS = "POS = ";						// 位置
	constexpr std::string_view SET_VEC = "VEC = ";						// 跳ねる向き
	constexpr std::string_view SET_POWER = "POWER = ";					// 跳ねる強さ
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CSpringBlockHandler::CSpringBlockHandler(std::vector<IParentable*> &vpParentable) : m_vpParentable(vpParentable)
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CSpringBlockHandler::~CSpringBlockHandler()
{
}

//==================================================================================
// --- ブロック開始判定 ---
//==================================================================================
bool CSpringBlockHandler::IsBegin(std::string_view cleanLine) const
{
	return cleanLine == SPRING_BEGIN;
}

//==================================================================================
// --- ブロック終了判定 ---
//==================================================================================
bool CSpringBlockHandler::IsEnd(std::string_view cleanLine) const
{
	return cleanLine == SPRING_END;
}

//==================================================================================
// --- ブロック開始時の処理 ---
//==================================================================================
void CSpringBlockHandler::OnBegin(void)
{ // 前のブロックで読み込んだ値をリセット
	m_pos = VECTOR3_NULL;
	m_vec = VECTOR3_UP;
	m_fPower = 0.0f;
}

//==================================================================================
// --- ブロック内の一行の読み込み処理 ---
//==================================================================================
void CSpringBlockHandler::ReadLine(std::string_view cleanLine)
{
	if (auto value = StringUtil::GetValue(cleanLine, SET_POS))
	{ // 位置の情報だった場合、読み込み
		m_pos = StringUtil::ToVector3(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_VEC))
	{ // 跳ねる向きの情報だった場合、読み込み
		m_vec = StringUtil::ToVector3(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_POWER))
	{ // 跳ねる強さの情報だった場合、読み込み
		m_fPower = StringUtil::ToFloat(*value);
	}
}

//==================================================================================
// --- ブロック終了時の処理 ---
//==================================================================================
void CSpringBlockHandler::OnEnd(void)
{ // バネを設置し、ステージを親にするオブジェクトとして追加
	CSpring *pSpring = CSpring::Create(m_pos, m_vec, m_fPower);
	if (pSpring != nullptr) m_vpParentable.push_back(pSpring);
}
