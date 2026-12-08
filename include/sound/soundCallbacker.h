//==================================================================================
// 
// サウンドのコールバッククラスのヘッダーファイル [soundCallbacker.h]
// Author : TENMA SAITO
// Date   : 2026/5/17
// 
//==================================================================================
#ifndef _SOUND_CALLBACKER_H_		// インクルードガード
#define _SOUND_CALLBACKER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"

//**********************************************************************************
// *** サウンドのコールバッククラス ***
//**********************************************************************************
class CSoundCallbacker : public IXAudio2VoiceCallback
{
public:
	CSoundCallbacker();
	~CSoundCallbacker();

	void STDMETHODCALLTYPE OnBufferEnd(void *pBufferContext) override;
	void STDMETHODCALLTYPE OnBufferStart(void *pBufferContext) override;
	void STDMETHODCALLTYPE OnLoopEnd(void *pBufferContext) override;
	void STDMETHODCALLTYPE OnStreamEnd(void) override;
	void STDMETHODCALLTYPE OnVoiceError(void *pBufferContext, const HRESULT Error) override;
	void STDMETHODCALLTYPE OnVoiceProcessingPassEnd(void) override;
	void STDMETHODCALLTYPE OnVoiceProcessingPassStart(const UINT32 BytesRequired) override;
	bool GetPlay(void) const;
	HRESULT GetError(void) const;

private:
	bool m_bPlay = false;			// 再生状態
	HRESULT m_error = S_OK;		// 最後に起きたエラー
};
#endif
