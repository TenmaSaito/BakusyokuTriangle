//==================================================================================
//
// 汎用スクリプト読み込みクラスのソースファイル [defaultScriptLoader.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/defaultScriptLoader.h"
#include "core/scriptBlockHandler.h"

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CDefaultScriptLoader::CDefaultScriptLoader()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CDefaultScriptLoader::~CDefaultScriptLoader()
{
}

//==================================================================================
// --- 読み込み処理 ---
//==================================================================================
HRESULT CDefaultScriptLoader::Load(std::string_view path)
{
	if (Open(path) == false)
	{ // ファイルオープン失敗時
		return E_FAIL;
	}

	if (SeekScriptBegin() == false)
	{ // スクリプト開始キーワードが見つからなかった場合
		Close();
		return E_FAIL;
	}

	HRESULT hr = S_OK;		// 読み込み結果
	bool bEnd = false;					// 読み込みを打ち切るか
	std::optional<std::string> line;	// 読み込んだ文字列

	while (bEnd == false)
	{ // 文字列を一列読み込み
		line = ReadCleanLine();
		if (line.has_value() == false || IsScriptEnd(*line))
		{ // 読み込み終了
			break;
		}

		for (auto &pHandle : m_vpHandler)
		{ // この行で始まるブロックのハンドラーを探す
			if (pHandle->IsBegin(*line) == false) continue;

			// ブロック開始時の処理
			pHandle->OnBegin();

			while (1)
			{ // 文字列を一列読み込み
				line = ReadCleanLine();
				if (line.has_value() == false || IsScriptEnd(*line))
				{ // ブロックが閉じないまま終わった
					hr = E_FAIL;
					bEnd = true;
					break;
				}

				if (pHandle->IsEnd(*line))
				{ // ブロック終了
					pHandle->OnEnd();
					break;
				}

				// 読み込み処理
				pHandle->ReadLine(*line);
			}
			break;
		}
	}

	// ファイルを閉じる
	Close();
	return hr;
}

//==================================================================================
// --- ハンドル追加処理 ---
//==================================================================================
void CDefaultScriptLoader::AddHandler(std::unique_ptr<IScriptBlockHandler> pHandler)
{
	m_vpHandler.push_back(std::move(pHandler));
}