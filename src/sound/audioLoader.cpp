//==================================================================================
//
// オーディオ用スクリプト読み込みクラスのソースファイル [audioLoader.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "sound/audioLoader.h"
#include "sound/sound.h"
#include "util/stringUtil.h"
#include <cctype>

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	// スクリプトの読み込む各キーワードの意味
	constexpr std::string_view SET_ENABLE_SOUND = "ENABLE_SOUND = ";	// サウンド有効フラグ
	constexpr std::string_view SET_SOUND_VOLUME = "SOUND_VOLUME = ";	// 全体の音量

	constexpr std::string_view VALUE_TRUE = "TRUE";		// 真を表す文字列

	//==============================================================================
	// --- 文字列をboolに変換 (TRUE / 1 なら真、大文字小文字は区別しない) ---
	//==============================================================================
	bool ToBool(std::string_view str)
	{
		std::string sValue = StringUtil::Trim(str);
		if (sValue == "1") return true;
		if (sValue.size() != VALUE_TRUE.size()) return false;

		for (size_t nCnt = 0; nCnt < sValue.size(); nCnt++)
		{ // 一文字ずつ比較
			if (std::toupper(static_cast<unsigned char>(sValue[nCnt])) != VALUE_TRUE[nCnt]) return false;
		}

		return true;
	}
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CAudioLoader::CAudioLoader()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CAudioLoader::~CAudioLoader()
{
}

//==================================================================================
// --- スクリプト読み込み処理 ---
//==================================================================================
HRESULT CAudioLoader::Load(std::string_view path)
{ // null参照防止
	if (m_pSound == nullptr) return E_POINTER;

	if (Open(path) == false)
	{ // ファイルオープン失敗時
		return E_FAIL;
	}

	if (SeekScriptBegin() == false)
	{ // スクリプト開始キーワードが見つからなかった場合
		Close();
		return E_FAIL;
	}

	std::optional<std::string> line;		// 読み込んだ文字列

	while (1)
	{ // 文字列を一列読み込み
		line = ReadCleanLine();
		if (line.has_value() == false || IsScriptEnd(*line))
		{ // 読み込み終了
			break;
		}

		std::string &sLine = line.value();		// 読み込んだ文字列
		if (auto value = StringUtil::GetValue(sLine, SET_ENABLE_SOUND))
		{ // サウンド有効フラグを設定
			m_pSound->SetEnable(ToBool(*value));
		}
		else if (auto value = StringUtil::GetValue(sLine, SET_SOUND_VOLUME))
		{ // 全体の音量を設定
			m_pSound->SetVolume(StringUtil::ToFloat(*value));
		}
	}

	// ファイルを閉じる
	Close();

	return S_OK;		// 読み込み成功
}
