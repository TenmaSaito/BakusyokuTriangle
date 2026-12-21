//==================================================================================
//
// リソース事前読み込みブロック処理クラスのソースファイル [preloadBlockHandler.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/stage/blockHandler/preloadBlockHandler.h"
#include "util/stringUtil.h"
#include "render/texture.h"
#include "render/xfile.h"
#include "render/shader.h"
#include "core/serviceLocator.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view PRELOAD_BEGIN = "PRELOAD";
	constexpr std::string_view PRELOAD_END = "END_PRELOAD";
	constexpr std::string_view SET_TEXTURE = "TEXTURE_FILENAME = ";		// テクスチャのパス
	constexpr std::string_view SET_MODEL = "MODEL_FILENAME = ";			// モデルのパス
	constexpr std::string_view SET_SHADER = "SHADER_FILENAME = ";		// シェーダーのパス
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CPreloadBlockHandler::CPreloadBlockHandler(CTexture *pTexture) : m_pTexture(pTexture)
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CPreloadBlockHandler::~CPreloadBlockHandler()
{
}

//==================================================================================
// --- ブロック開始判定 ---
//==================================================================================
bool CPreloadBlockHandler::IsBegin(std::string_view cleanLine) const
{
	return cleanLine == PRELOAD_BEGIN;
}

//==================================================================================
// --- ブロック終了判定 ---
//==================================================================================
bool CPreloadBlockHandler::IsEnd(std::string_view cleanLine) const
{
	return cleanLine == PRELOAD_END;
}

//==================================================================================
// --- ブロック開始時の処理 ---
//==================================================================================
void CPreloadBlockHandler::OnBegin(void)
{ // 保持する値がないため、処理なし
}

//==================================================================================
// --- ブロック内の一行の読み込み処理 ---
//==================================================================================
void CPreloadBlockHandler::ReadLine(std::string_view cleanLine)
{ // パスが読み込まれた時点で即座にリソースを読み込む
	if (auto value = StringUtil::GetValue(cleanLine, SET_TEXTURE))
	{ // テクスチャパスだった場合、読み込み
		if (m_pTexture != nullptr) m_pTexture->Register(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_MODEL))
	{ // モデルパスだった場合、読み込み
		if (CXFile *pXFile = CServiceLocator::GetXFile()) pXFile->Register(*value);
	}
	else if (auto value = StringUtil::GetValue(cleanLine, SET_SHADER))
	{ // シェーダーパスだった場合、読み込み
		if (CShader *pShader = CServiceLocator::GetShader()) pShader->Register(*value);
	}
}

//==================================================================================
// --- ブロック終了時の処理 ---
//==================================================================================
void CPreloadBlockHandler::OnEnd(void)
{ // 読み込みはReadLineで済んでいるため、処理なし
}
