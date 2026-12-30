//==================================================================================
//
// プレイヤー設置ブロック処理クラスのソースファイル [playerBlockHandler.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/stage/blockHandler/playerBlockHandler.h"
#include "util/stringUtil.h"
#include "game/player/player.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view PLAYER_BEGIN = "PLAYERSET";
	constexpr std::string_view PLAYER_END = "END_PLAYERSET";
	constexpr std::string_view SET_POS = "POS = ";						// 位置
	constexpr std::string_view SET_RADIUS = "RADIUS = ";				// 当たり判定の半径
	constexpr std::string_view SET_MODEL = "MODEL_FILENAME = ";			// モデルのパス
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CPlayerBlockHandler::CPlayerBlockHandler(std::vector<IParentable*> &vpParentable) : m_vpParentable(vpParentable)
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CPlayerBlockHandler::~CPlayerBlockHandler()
{
}

//==================================================================================
// --- ブロック開始判定 ---
//==================================================================================
bool CPlayerBlockHandler::IsBegin(std::string_view cleanLine) const
{
	return cleanLine == PLAYER_BEGIN;
}

//==================================================================================
// --- ブロック終了判定 ---
//==================================================================================
bool CPlayerBlockHandler::IsEnd(std::string_view cleanLine) const
{
	return cleanLine == PLAYER_END;
}

//==================================================================================
// --- ブロック開始時の処理 ---
//==================================================================================
void CPlayerBlockHandler::OnBegin(void)
{ // 前のブロックで読み込んだ値をリセット
	m_sModelPath.clear();
	m_pos = VECTOR3_NULL;
	m_fRadius = 0.0f;
}

//==================================================================================
// --- ブロック内の一行の読み込み処理 ---
//==================================================================================
void CPlayerBlockHandler::ReadLine(std::string_view cleanLine)
{
	if (auto value = StringUtil::GetValue(cleanLine, SET_POS))
	{ // 位置の情報だった場合、読み込み
		m_pos = StringUtil::ToVector3(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_RADIUS))
	{ // 半径の情報だった場合、読み込み
		m_fRadius = StringUtil::ToFloat(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_MODEL))
	{ // モデルパス情報だった場合、読み込み
		m_sModelPath = *value;
	}
}

//==================================================================================
// --- ブロック終了時の処理 ---
//==================================================================================
void CPlayerBlockHandler::OnEnd(void)
{ // プレイヤーを設置し、ステージを親にするオブジェクトとして追加
	CPlayer *pPlayer = CPlayer::Create(m_sModelPath.c_str(), m_pos, m_fRadius);
	m_vpParentable.push_back(pPlayer);
}
