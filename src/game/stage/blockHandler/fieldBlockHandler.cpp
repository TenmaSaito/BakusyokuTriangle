//==================================================================================
//
// 床設置ブロック処理クラスのソースファイル [fieldBlockHandler.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/stage/blockHandler/fieldBlockHandler.h"
#include "util/stringUtil.h"
#include "game/stage/stage.h"
#include "core/serviceLocator.h"
#include "render/renderer.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view FIELD_BEGIN = "FIELDSET";
	constexpr std::string_view FIELD_END = "END_FIELDSET";
	constexpr std::string_view SET_POS = "POS = ";						// 位置
	constexpr std::string_view SET_SIZE = "SIZE = ";					// サイズ
	constexpr std::string_view SET_TEXTURE = "TEXTURE_FILENAME = ";		// テクスチャのパス
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CFieldBlockHandler::CFieldBlockHandler(CStage *&pStage) : m_pStage(pStage)
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CFieldBlockHandler::~CFieldBlockHandler()
{
}

//==================================================================================
// --- ブロック開始判定 ---
//==================================================================================
bool CFieldBlockHandler::IsBegin(std::string_view cleanLine) const
{
	return cleanLine == FIELD_BEGIN;
}

//==================================================================================
// --- ブロック終了判定 ---
//==================================================================================
bool CFieldBlockHandler::IsEnd(std::string_view cleanLine) const
{
	return cleanLine == FIELD_END;
}

//==================================================================================
// --- ブロック開始時の処理 ---
//==================================================================================
void CFieldBlockHandler::OnBegin(void)
{ // 前のブロックで読み込んだ値をリセット
	m_sTexturePath.clear();
	m_pos = VECTOR3_NULL;
	m_size = VECTOR2_NULL;
}

//==================================================================================
// --- ブロック内の一行の読み込み処理 ---
//==================================================================================
void CFieldBlockHandler::ReadLine(std::string_view cleanLine)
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
void CFieldBlockHandler::OnEnd(void)
{ // 床を設置し、LCDの描画結果をテクスチャに設定
	CStage *pStage = CStage::Create(m_pos, VECTOR3_NULL, m_size);
	pStage->BindTexture(CServiceLocator::GetRenderer()->GetTargetTexture(static_cast<int>(CMRTManager::TARGET::LCD)));

	// 設置したステージを受け取り先に渡す
	m_pStage = pStage;
}
