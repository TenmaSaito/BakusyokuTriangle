//==================================================================================
// 
// サウンドクラスのヘッダーファイル [sound.h]
// Author : TENMA SAITO
// Date   : 2026/5/17
// 
//==================================================================================
#ifndef _SOUND_H_
#define _SOUND_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "util/enumUtil.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define ENABLE_SOUND		// サウンド有効マクロ

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CSoundCallbacker;		// XAudio2のコールバッククラス

//**********************************************************************************
// *** サウンドクラス ***
//**********************************************************************************
class CSound
{
public:
	//******************************************************************************
	// *** サウンドの種類 ***
	//******************************************************************************
	enum class LABEL
	{
		BGM_TITLE = 0,	// タイトル画面のBGM
		BGM_INGAME,		// ゲーム画面のBGM
		BGM_RESULT,		// リザルト画面のBGM
		BGM_TUTORIAL,	// イントロからチュートリアル中のBGM
		SE_BITE,		// 咀嚼音
		SE_SUCCESS,	// 成功音
		SE_FAIL,		// 失敗音
		SE_ENTER,		// PRESS ENTERの決定音
		SE_UI_SELECT,	// 項目の選択音
		SE_UI_DECIDE,	// 決定音
		SE_UI_PAUSE,	// ポーズを開く音
		SE_BOUNCE,	// 跳ね返る音
		SE_SPAWN,		// 出現音
		SE_NOTIFY,	// 通知音
		MAX
	};

	// 有効値かどうかの判定
	static constexpr bool IsValid(const LABEL value) noexcept
	{
		return EnumUtil::InRange(value, LABEL::BGM_TITLE, LABEL::MAX);
	}

	CSound();
	~CSound();

	HRESULT Init(const HWND hWnd);
	void Uninit(void);
	void Play(const LABEL label);
	void Stop(const LABEL label);
	void Stop(void);
	void Pause(const bool bPause, const LABEL label);
	void Pause(const bool bPause);
	void CrossFade(const LABEL nextLabel);
	void SetPitch(const LABEL label, const float fPitch = 1.0f);
	bool GetPlay(const LABEL label) const;
	HRESULT GetError(const LABEL label) const;

	void SetEnable(const bool bEnable);
	bool GetEnable(void) const { return m_bEnable; }
	void SetVolume(const float fVolume);
	float GetVolume(void) const { return m_fVolume; }

private:
	// オーディオ再生に必要なバッファ構造体
	struct Buffer
	{
		IXAudio2SourceVoice *pSourceVoice = nullptr;	// ソースボイス
		CSoundCallbacker *pCallback = nullptr;			// コールバック
		BYTE *pDataAudio = nullptr;		// オーディオデータ
		DWORD dwSizeAudio = 0;			// オーディオデータサイズ
	};

	HRESULT CheckChunk(const HANDLE hFile, const DWORD format, DWORD *pChunkSize, DWORD *pChunkDataPosition);
	HRESULT ReadChunkData(const HANDLE hFile, void *pBuffer, const DWORD dwBuffersize, const DWORD dwBufferoffset);

	IXAudio2 *m_pXAudio2 = nullptr;								// XAudio2オブジェクトへのインターフェイス
	IXAudio2MasteringVoice *m_pMasteringVoice = nullptr;		// マスターボイス
	Buffer m_aBuffer[EnumUtil::ToIndex(LABEL::MAX)] = {};							// 各サウンドのバッファ
	bool m_bEnable = true;		// サウンド有効フラグ
	float m_fVolume = 1.0f;		// 全体の音量 (マスターボイスの音量)
};
#endif