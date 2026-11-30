//==================================================================================
// 
// サウンドクラスのソースファイル [sound.cpp]
// Author : TENMA SAITO
// Date   : 2026/5/17
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "sound/sound.h"

//**********************************************************************************
// *** コールバッククラス ***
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

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr float SOUND_VOLUME = 0.2f;	// 音量

	// サウンド情報
	struct SoundInfo
	{
		std::string_view sFilename;	// ファイル名
		int nCntLoop;				// ループカウント
	};

	constexpr SoundInfo SOUND_INFO[EnumUtil::ToIndex(CSound::LABEL::MAX)] =		// サウンド情報
	{
		{"data/SOUND/BGM/fancy_pop_title.wav", -1},	// タイトル画面のBGM
		{"data/SOUND/BGM/bright_pop_80.wav", -1},	// ゲーム画面のBGM
		{"data/SOUND/BGM/enjoy_meal_result.wav", -1},	// リザルト画面のBGM
		{"data/SOUND/SE/bite.wav", 0},				// 咀嚼音
		{"data/SOUND/SE/correct_175.wav", 0},		// 成功音
		{"data/SOUND/SE/incorrect_175.wav", 0},		// 失敗音
	};
}

//**********************************************************************************
// *** サウンドクラス ***
//**********************************************************************************
//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CSound::CSound()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CSound::~CSound()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CSound::Init(const HWND hWnd)
{
	if (!m_bEnable) return S_OK;		// サウンド無効時は何もしない
	HRESULT hr;

	// COMライブラリの初期化
	hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
	if (FAILED(hr))
	{
		MessageBox(hWnd, "COMライブラリの初期化に失敗！", "警告！", MB_ICONWARNING);

		return E_FAIL;
	}

	// XAudio2オブジェクトの作成
	hr = XAudio2Create(&m_pXAudio2, 0);
	if (FAILED(hr))
	{
		MessageBox(hWnd, "XAudio2オブジェクトの作成に失敗！", "警告！", MB_ICONWARNING);

		// COMライブラリの終了処理
		CoUninitialize();

		return E_FAIL;
	}

	// マスターボイスの生成
	hr = m_pXAudio2->CreateMasteringVoice(&m_pMasteringVoice);
	if (FAILED(hr))
	{
		MessageBox(hWnd, "マスターボイスの生成に失敗！", "警告！", MB_ICONWARNING);

		if (m_pXAudio2 != nullptr)
		{ // NULLでは無ければ
			// XAudio2オブジェクトの開放
			m_pXAudio2->Release();
			m_pXAudio2 = nullptr;
		}

		// COMライブラリの終了処理
		CoUninitialize();

		return E_FAIL;
	}

	// 全体の音量を設定
	m_pMasteringVoice->SetVolume(m_fVolume);

	// サウンドデータの初期化
	for (int nCntSound = 0; nCntSound < EnumUtil::ToUnderlying(LABEL::MAX); nCntSound++)
	{
		Buffer &buf = m_aBuffer[nCntSound];		// 対象のバッファ
		HANDLE hFile;
		DWORD dwChunkSize = 0;
		DWORD dwChunkPosition = 0;
		DWORD dwFiletype;
		WAVEFORMATEXTENSIBLE wfx;
		XAUDIO2_BUFFER buffer;

		// バッファのクリア
		memset(&wfx, 0, sizeof(WAVEFORMATEXTENSIBLE));
		memset(&buffer, 0, sizeof(XAUDIO2_BUFFER));

		// サウンドデータファイルの生成
		hFile = CreateFile(SOUND_INFO[nCntSound].sFilename.data(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
		if (hFile == INVALID_HANDLE_VALUE)
		{
			MessageBox(hWnd, "サウンドデータファイルの生成に失敗！(1)", "警告！", MB_ICONWARNING);

			return HRESULT_FROM_WIN32(GetLastError());
		}

		if (SetFilePointer(hFile, 0, NULL, FILE_BEGIN) == INVALID_SET_FILE_POINTER)
		{// ファイルポインタを先頭に移動
			MessageBox(hWnd, "サウンドデータファイルの生成に失敗！(2)", "警告！", MB_ICONWARNING);

			return HRESULT_FROM_WIN32(GetLastError());
		}

		// WAVEファイルのチェック
		hr = CheckChunk(hFile, 'FFIR', &dwChunkSize, &dwChunkPosition);
		if (FAILED(hr))
		{
			MessageBox(hWnd, "WAVEファイルのチェックに失敗！(1)", "警告！", MB_ICONWARNING);

			return S_FALSE;
		}

		// チャンクデータの読み込み
		hr = ReadChunkData(hFile, &dwFiletype, sizeof(DWORD), dwChunkPosition);
		if (FAILED(hr))
		{
			MessageBox(hWnd, "WAVEファイルのチェックに失敗！(2)", "警告！", MB_ICONWARNING);

			return S_FALSE;
		}

		if (dwFiletype != 'EVAW')
		{
			MessageBox(hWnd, "WAVEファイルのチェックに失敗！(3)", "警告！", MB_ICONWARNING);

			return S_FALSE;
		}

		// フォーマットチェック
		hr = CheckChunk(hFile, ' tmf', &dwChunkSize, &dwChunkPosition);
		if (FAILED(hr))
		{
			MessageBox(hWnd, "フォーマットチェックに失敗！(1)", "警告！", MB_ICONWARNING);

			return S_FALSE;
		}

		// チャンクデータの読み込み
		hr = ReadChunkData(hFile, &wfx, dwChunkSize, dwChunkPosition);
		if (FAILED(hr))
		{
			MessageBox(hWnd, "フォーマットチェックに失敗！(2)", "警告！", MB_ICONWARNING);

			return S_FALSE;
		}

		// データチェック
		hr = CheckChunk(hFile, 'atad', &buf.dwSizeAudio, &dwChunkPosition);
		if (FAILED(hr))
		{
			MessageBox(hWnd, "オーディオデータ読み込みに失敗！(1)", "警告！", MB_ICONWARNING);

			return S_FALSE;
		}

		// チャンクデータの読み込み
		buf.pDataAudio = new BYTE[buf.dwSizeAudio];
		if (buf.pDataAudio == nullptr)
		{
			MessageBox(hWnd, "オーディオデータ読み込みに失敗！(2-1)", "警告！", MB_ICONWARNING);

			return S_FALSE;
		}

		hr = ReadChunkData(hFile, buf.pDataAudio, buf.dwSizeAudio, dwChunkPosition);
		if (FAILED(hr))
		{
			MessageBox(hWnd, "オーディオデータ読み込みに失敗！(2-2)", "警告！", MB_ICONWARNING);

			return S_FALSE;
		}

		// コールバックのインスタンス生成
		buf.pCallback = new CSoundCallbacker;
		if (buf.pCallback == nullptr)
		{
			MessageBox(hWnd, "コールバックの生成に失敗！", "警告！", MB_ICONWARNING);

			return S_FALSE;
		}

		// ソースボイスの生成
		hr = m_pXAudio2->CreateSourceVoice(&buf.pSourceVoice, &(wfx.Format), 0, XAUDIO2_DEFAULT_FREQ_RATIO,
			buf.pCallback);
		if (FAILED(hr))
		{
			MessageBox(hWnd, "ソースボイスの生成に失敗！", "警告！", MB_ICONWARNING);

			return S_FALSE;
		}

		// バッファの値設定
		memset(&buffer, 0, sizeof(XAUDIO2_BUFFER));
		buffer.AudioBytes = buf.dwSizeAudio;
		buffer.pAudioData = buf.pDataAudio;
		buffer.Flags = XAUDIO2_END_OF_STREAM;
		buffer.LoopCount = SOUND_INFO[nCntSound].nCntLoop;

		// オーディオバッファの登録
		buf.pSourceVoice->SubmitSourceBuffer(&buffer);

		// 音量設定
		buf.pSourceVoice->SetVolume(SOUND_VOLUME);

		// ファイルをクローズ
		CloseHandle(hFile);
	}
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CSound::Uninit(void)
{
	if (m_pXAudio2 == nullptr) return;		// 初期化されていなければ何もしない
	for (int nCntSound = 0; nCntSound < EnumUtil::ToUnderlying(LABEL::MAX); nCntSound++)
	{
		Buffer &buf = m_aBuffer[nCntSound];		// 対象のバッファ
		if (buf.pSourceVoice != nullptr)
		{
			// 一時停止
			buf.pSourceVoice->Stop(0);

			// ソースボイスの破棄
			buf.pSourceVoice->DestroyVoice();
		}

		// コールバックインスタンスの破棄 (ソースボイス破棄後に行う)
		delete buf.pCallback;

		// オーディオデータの開放
		delete[] buf.pDataAudio;

		// バッファを初期状態に戻す
		buf = {};
	}

	// マスターボイスの破棄
	if (m_pMasteringVoice != nullptr)
	{
		m_pMasteringVoice->DestroyVoice();
		m_pMasteringVoice = nullptr;
	}

	if (m_pXAudio2 != nullptr)
	{
		// XAudio2オブジェクトの開放
		m_pXAudio2->Release();
		m_pXAudio2 = nullptr;
	}

	// COMライブラリの終了処理
	CoUninitialize();
}

//==================================================================================
// --- セグメント再生処理 (再生中なら停止) ---
//==================================================================================
void CSound::Play(const LABEL label)
{
	if (!m_bEnable) return;		// サウンド無効時は何もしない
	if (!IsValid(label)) return;		// 無効なラベル

	const Buffer &buf = m_aBuffer[EnumUtil::ToIndex(label)];		// 対象のバッファ

	XAUDIO2_VOICE_STATE xa2state;
	XAUDIO2_BUFFER buffer;

	// バッファの値設定
	memset(&buffer, 0, sizeof(XAUDIO2_BUFFER));
	buffer.AudioBytes = buf.dwSizeAudio;
	buffer.pAudioData = buf.pDataAudio;
	buffer.Flags = XAUDIO2_END_OF_STREAM;
	buffer.LoopCount = SOUND_INFO[EnumUtil::ToIndex(label)].nCntLoop;

	// 状態取得
	buf.pSourceVoice->GetState(&xa2state);
	if (xa2state.BuffersQueued != 0)
	{// 再生中
		// 一時停止
		buf.pSourceVoice->Stop(0);

		// オーディオバッファの削除
		buf.pSourceVoice->FlushSourceBuffers();
	}

	// オーディオバッファの登録
	buf.pSourceVoice->SubmitSourceBuffer(&buffer);

	// 再生
	buf.pSourceVoice->Start(0);
}

//==================================================================================
// --- セグメント停止処理 (ラベル指定) ---
//==================================================================================
void CSound::Stop(const LABEL label)
{
	if (!m_bEnable) return;		// サウンド無効時は何もしない
	if (!IsValid(label)) return;		// 無効なラベル

	const Buffer &buf = m_aBuffer[EnumUtil::ToIndex(label)];		// 対象のバッファ

	XAUDIO2_VOICE_STATE xa2state;

	// 状態取得
	buf.pSourceVoice->GetState(&xa2state);
	if (xa2state.BuffersQueued != 0)
	{// 再生中
		// 一時停止
		buf.pSourceVoice->Stop(0);

		// オーディオバッファの削除
		buf.pSourceVoice->FlushSourceBuffers();
	}
}

//==================================================================================
// --- セグメント停止処理 (全て) ---
//==================================================================================
void CSound::Stop(void)
{ // 停止
	if (!m_bEnable) return;		// サウンド無効時は何もしない
	for (int nCntSound = 0; nCntSound < EnumUtil::ToUnderlying(LABEL::MAX); nCntSound++)
	{
		Buffer &buf = m_aBuffer[nCntSound];		// 対象のバッファ
		if (buf.pSourceVoice != nullptr)
		{ // 一時停止
			buf.pSourceVoice->Stop(0);

			// オーディオバッファの削除
			buf.pSourceVoice->FlushSourceBuffers();
		}
	}
}

//==================================================================================
// --- セグメントの一時停止処理 (全て) ---
//==================================================================================
void CSound::Pause(const bool bPause, const LABEL label)
{
	if (!m_bEnable) return;		// サウンド無効時は何もしない
	if (!IsValid(label)) return;		// 無効なラベル

	const Buffer &buf = m_aBuffer[EnumUtil::ToIndex(label)];		// 対象のバッファ

	if (buf.pSourceVoice != nullptr)
	{ // 一時停止
		if (bPause == true)
		{ // 停止
			buf.pSourceVoice->Stop(0);
		}
		else
		{ // 再生
			buf.pSourceVoice->Start(0);
		}
	}
}

//==================================================================================
// --- セグメントの一時停止処理 ---
//==================================================================================
void CSound::Pause(const bool bPause)
{ // 一時停止
	if (!m_bEnable) return;		// サウンド無効時は何もしない
	for (int nCntSound = 0; nCntSound < EnumUtil::ToUnderlying(LABEL::MAX); nCntSound++)
	{
		Pause(bPause, static_cast<LABEL>(nCntSound));
	}
}

void CSound::CrossFade(const LABEL nextLabel)
{

}

//==================================================================================
// --- セグメントのピッチ変更処理 ---
//==================================================================================
void CSound::SetPitch(const LABEL label, const float fPitch)
{
	if (!m_bEnable) return;		// サウンド無効時は何もしない
	if (!IsValid(label)) return;		// 無効なラベル

	const Buffer &buf = m_aBuffer[EnumUtil::ToIndex(label)];		// 対象のバッファ

	buf.pSourceVoice->SetFrequencyRatio(fPitch);
}

//==================================================================================
// --- 再生状態取得処理 ---
//==================================================================================
bool CSound::GetPlay(const LABEL label) const
{
	bool bPlay = false;		// 再生状態
	if (!m_bEnable) return false;		// サウンド無効時は何もしない
	if (!IsValid(label)) return false;		// 無効なラベル

	const Buffer &buf = m_aBuffer[EnumUtil::ToIndex(label)];		// 対象のバッファ

	if (buf.pCallback != nullptr)
	{ // NULLでなければ
		bPlay = buf.pCallback->GetPlay();
	}
	return bPlay;
}

//==================================================================================
// --- エラー取得処理 ---
//==================================================================================
HRESULT CSound::GetError(const LABEL label) const
{
	HRESULT hr = S_OK;		// エラー
	if (!m_bEnable) return S_OK;		// サウンド無効時は何もしない
	if (!IsValid(label)) return E_INVALIDARG;		// 無効なラベル

	const Buffer &buf = m_aBuffer[EnumUtil::ToIndex(label)];		// 対象のバッファ

	if (buf.pCallback != nullptr)
	{ // NULLでなければ
		hr = buf.pCallback->GetError();
	}
	return hr;
}

//==================================================================================
// --- サウンド有効フラグ設定処理 (Init前に呼ぶこと) ---
//==================================================================================
void CSound::SetEnable(const bool bEnable)
{
	if (m_pXAudio2 != nullptr) return;		// 初期化済みなら変更しない

	m_bEnable = bEnable;
}

//==================================================================================
// --- 全体の音量設定処理 ---
//==================================================================================
void CSound::SetVolume(const float fVolume)
{
	m_fVolume = fVolume;

	if (m_pMasteringVoice != nullptr)
	{ // 初期化済みなら即時反映
		m_pMasteringVoice->SetVolume(m_fVolume);
	}
}

//==================================================================================
// --- チャンクのチェック処理 ---
//==================================================================================
HRESULT CSound::CheckChunk(const HANDLE hFile, const DWORD format, DWORD *pChunkSize, DWORD *pChunkDataPosition)
{
	HRESULT hr = S_OK;
	DWORD dwRead;
	DWORD dwChunkType;
	DWORD dwChunkDataSize;
	DWORD dwRIFFDataSize = 0;
	DWORD dwFileType;
	DWORD dwBytesRead = 0;
	DWORD dwOffset = 0;

	if (SetFilePointer(hFile, 0, NULL, FILE_BEGIN) == INVALID_SET_FILE_POINTER)
	{// ファイルポインタを先頭に移動
		return HRESULT_FROM_WIN32(GetLastError());
	}

	while (hr == S_OK)
	{
		if (ReadFile(hFile, &dwChunkType, sizeof(DWORD), &dwRead, NULL) == 0)
		{// チャンクの読み込み
			hr = HRESULT_FROM_WIN32(GetLastError());
		}

		if (ReadFile(hFile, &dwChunkDataSize, sizeof(DWORD), &dwRead, NULL) == 0)
		{// チャンクデータの読み込み
			hr = HRESULT_FROM_WIN32(GetLastError());
		}

		switch (dwChunkType)
		{
		case 'FFIR':
			dwRIFFDataSize = dwChunkDataSize;
			dwChunkDataSize = sizeof(DWORD);
			if (ReadFile(hFile, &dwFileType, sizeof(DWORD), &dwRead, NULL) == 0)
			{// ファイルタイプの読み込み
				hr = HRESULT_FROM_WIN32(GetLastError());
			}
			break;

		default:
			if (SetFilePointer(hFile, dwChunkDataSize, NULL, FILE_CURRENT) == INVALID_SET_FILE_POINTER)
			{// ファイルポインタをチャンクデータ分移動
				return HRESULT_FROM_WIN32(GetLastError());
			}
		}

		dwOffset += sizeof(DWORD) * 2;
		if (dwChunkType == format)
		{
			*pChunkSize = dwChunkDataSize;
			*pChunkDataPosition = dwOffset;

			return S_OK;
		}

		dwOffset += dwChunkDataSize;
		if (dwBytesRead >= dwRIFFDataSize)
		{
			return S_FALSE;
		}
	}

	return S_OK;
}

//==================================================================================
// --- チャンクデータの読み込み処理 ---
//==================================================================================
HRESULT CSound::ReadChunkData(const HANDLE hFile, void *pBuffer, const DWORD dwBuffersize, const DWORD dwBufferoffset)
{
	DWORD dwRead;

	if (SetFilePointer(hFile, dwBufferoffset, NULL, FILE_BEGIN) == INVALID_SET_FILE_POINTER)
	{// ファイルポインタを指定位置まで移動
		return HRESULT_FROM_WIN32(GetLastError());
	}

	if (ReadFile(hFile, pBuffer, dwBuffersize, &dwRead, NULL) == 0)
	{// データの読み込み
		return HRESULT_FROM_WIN32(GetLastError());
	}

	return S_OK;
}

//**********************************************************************************
// *** コールバッククラス ***
//**********************************************************************************
//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CSoundCallbacker::CSoundCallbacker()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CSoundCallbacker::~CSoundCallbacker()
{
}

//==================================================================================
// --- バッファ―処理終了時呼び出し処理 ---
//==================================================================================
void STDMETHODCALLTYPE CSoundCallbacker::OnBufferEnd(void *pBufferContext)
{
	m_bPlay = false;
}

//==================================================================================
// --- バッファ―処理開始時呼び出し処理 ---
//==================================================================================
void STDMETHODCALLTYPE CSoundCallbacker::OnBufferStart(void *pBufferContext)
{
	m_bPlay = true;
}

//==================================================================================
// --- ループ終了時呼び出し処理 ---
//==================================================================================
void STDMETHODCALLTYPE CSoundCallbacker::OnLoopEnd(void *pBufferContext)
{
	m_bPlay = false;
}

//==================================================================================
// --- 再生終了時呼び出し処理 ---
//==================================================================================
void STDMETHODCALLTYPE CSoundCallbacker::OnStreamEnd(void)
{
	m_bPlay = false;
}

//==================================================================================
// --- エラー発生時呼び出し処理 ---
//==================================================================================
void STDMETHODCALLTYPE CSoundCallbacker::OnVoiceError(void *pBufferContext, const HRESULT Error)
{
	// エラーを保存
	m_error = Error;
}

//==================================================================================
// --- 音声の処理パス終了直後の呼び出し処理 ---
//==================================================================================
void STDMETHODCALLTYPE CSoundCallbacker::OnVoiceProcessingPassEnd(void)
{

}

//==================================================================================
// --- データを読み取る直前の呼び出し処理 ---
//==================================================================================
void STDMETHODCALLTYPE CSoundCallbacker::OnVoiceProcessingPassStart(const UINT32 BytesRequired)
{

}

//==================================================================================
// --- 再生状態取得処理 ---
//==================================================================================
bool CSoundCallbacker::GetPlay(void) const
{
	return m_bPlay;
}

//==================================================================================
// --- 直近のエラー取得処理 ---
//==================================================================================
HRESULT CSoundCallbacker::GetError(void) const
{
	return m_error;
}