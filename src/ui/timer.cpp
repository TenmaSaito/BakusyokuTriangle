//==================================================================================
// 
// タイマークラスのソースファイル [timer.cpp]
// Author : TENMA SAITO
// Date   : 2026/5/20
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "ui/timer.h"
#include "object/2d/number.h"
#include "core/manager.h"
#include "render/renderer.h"
#include "util/util.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr int COUNTDOWN_FRAME = CManager::SecToFrame(1);	// 1秒減らすまでのフレーム数
}

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
const Vector3 INIT_POS = VECTOR3_NULL;		// 初期位置
const Vector2 INIT_SIZE = Vector2(50, 65);		// 初期サイズ
constexpr int INIT_TIME = 0;					// 初期タイマー
constexpr float NUMBER_MARGIN = 6.5f;				// 各桁の余裕

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CTimer *CTimer::Create(const Vector3 &pos, 
	const Vector2 &size,
	const int nNumNumber,
	const int nIdxTexture)
{
	CTimer *pTimer = new CTimer;		// 生成したタイマーへのポインタ
	if (pTimer != nullptr)
	{ // タイマーを初期化
		pTimer->Init(pos, size, nNumNumber, nIdxTexture);
	}

	return pTimer;
}

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CTimer *CTimer::Create(const Vector3 &pos,
	const Vector2 &size, 
	const int nNumNumber,
	const int nTime,
	const int nIdxTexture)
{
	CTimer *pTimer = new CTimer;		// 生成したタイマーへのポインタ
	if (pTimer != nullptr)
	{ // タイマーを初期化
		pTimer->Init(pos, size, nNumNumber, nTime, nIdxTexture);
	}

	return pTimer;
}

//==================================================================================
// --- 検索処理 ---
//==================================================================================
CTimer *CTimer::Find(void)
{
	return FindAnyObjectByType<CTimer>(DEFAULT_TIMER_PRIORITY);
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CTimer::CTimer(const int nPriority) : CObject(nPriority)
{ // タイプを指定
	SetType(TYPE::TIMER);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CTimer::~CTimer()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CTimer::Init(const Vector3 &pos,
	const Vector2 &size,
	const int nNumNumber,
	const int nIdxTexture)
{
	return Init(pos, size, nNumNumber, INIT_TIME, nIdxTexture);
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CTimer::Init(const Vector3 &pos, 
	const Vector2 &size, 
	const int nNumNumber, 
	const int nTime,
	const int nIdxTexture)
{
	Vector2 numSize;	// 数値1個当たりのサイズ

	// 引数を保存
	m_pos = pos;
	m_size = size;
	m_nIdxTexture = nIdxTexture;
	m_nTime = nTime;
	m_nNumTime = nNumNumber;

	if (nNumNumber > MAX_TIMERNUM)
	{ // タイマーの最大桁数以上の場合
		// 桁数を最大値に変更
		m_nNumTime = MAX_TIMERNUM;
	}

	// 数値のサイズを計算
	numSize.x = size.x / static_cast<float>(m_nNumTime);
	numSize.y = size.y;

	// 数値オブジェクトを作成
	for (int nCntNumber = 0; nCntNumber < m_nNumTime; nCntNumber++)
	{
		CNumber *pNumber = nullptr;		// 生成した数値オブジェクトへのポインタ
		Vector3 posCreate;				// 生成位置

		// 生成位置を計算
		posCreate.x = pos.x + ((numSize.x + NUMBER_MARGIN) * nCntNumber) + (numSize.x * 0.5f);
		posCreate.y = pos.y + (numSize.y * 0.5f);

		// 数値オブジェクトを生成
		pNumber = CNumber::Create(posCreate, numSize, Util::GetDigit(m_nTime, m_nNumTime, nCntNumber));
		if (pNumber != NULL)
		{ // 生成成功時
			// テクスチャ割り当て
			pNumber->BindTexture(nIdxTexture);

			// 生成したポインタを保存
			m_apNumber.at(nCntNumber).reset(pNumber);
		}
		else
		{ // 生成失敗
			return S_FALSE;
		}
	}

	// LCDに描画
	SetRenderTarget(CMRTManager::TARGET::LCD);

	// 初期化結果を返す
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CTimer::Uninit(void)
{
	for (auto &pNumber : m_apNumber)
	{ // タイマーが生成した数値オブジェクトを破棄
		SafeUniqueUninit(pNumber);
	}

	// 親クラスの終了処理
	CObject::Release();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CTimer::Update(const ManagerContext::RenderContext &context)
{
	if (m_nTime > 0 && GetCounterFrame() % COUNTDOWN_FRAME == 0 && m_bUpdate == true)
	{ // 0秒より大きい且つCOUNTDOWN_FRAME経ったらカウントダウン
		AddTimer(-1);
	}

	for (auto &pNumber : m_apNumber)
	{ // タイマーが生成した数値オブジェクトを更新
		if (pNumber != nullptr)
		{ // NULLではなかった場合、更新処理
			pNumber->Update();
		}
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CTimer::Draw(const ManagerContext::RenderContext &context)
{
	LPDIRECT3DDEVICE9 pDevice = context.pDevice;		// デバイスへのポインタ

	// αテストを有効化
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
	pDevice->SetRenderState(D3DRS_ALPHAREF, DEFAULT_ALPHA_REF);

	for (auto &pNumber : m_apNumber)
	{ // タイマーが生成した数値オブジェクトを描画
		if (pNumber != nullptr)
		{ // NULLではなかった場合、描画処理
			pNumber->Draw(context);
		}
	}

	// αテストを無効化
	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);
}

//==================================================================================
// --- タイマーの自動更新フラグ設定処理 ---
//==================================================================================
void CTimer::SetUpdate(const bool bUpdate)
{
	m_bUpdate = bUpdate;
}

//==================================================================================
// --- タイマーの自動更新フラグ取得処理 ---
//==================================================================================
bool CTimer::GetUpdate(void) const
{
	return m_bUpdate;
}

//==================================================================================
// --- タイマー設定処理 ---
//==================================================================================
void CTimer::SetTimer(const int nTime)
{
	// タイマーを設定
	m_nTime = nTime;

	for (int nCntNumber = 0; nCntNumber < m_nNumTime; nCntNumber++)
	{ // 各桁の数値オブジェクトに適用
		if (m_apNumber.at(nCntNumber) != nullptr)
		{ // NULLじゃなければ
			// 値を変更
			m_apNumber.at(nCntNumber)->SetNumber(Util::GetDigit(m_nTime, m_nNumTime, nCntNumber));
		}
	}
}

//==================================================================================
// --- タイマー追加処理 ---
//==================================================================================
void CTimer::AddTimer(const int nValue)
{
	SetTimer(m_nTime + nValue);
}

//==================================================================================
// --- タイマー取得処理 ---
//==================================================================================
int CTimer::GetTimer(void) const
{
	return m_nTime;
}

//==================================================================================
// --- 色設定処理 ---
//==================================================================================
void CTimer::SetColor(const Color &col)
{
	for (auto &pNumber : m_apNumber)
	{ // 各桁の数値オブジェクトに適用
		if (pNumber != nullptr) pNumber->SetColor(col);
	}
}

//==================================================================================
// --- 各桁の余白の取得処理 ---
//==================================================================================
float CTimer::GetNumberMargin(void) const
{
	return NUMBER_MARGIN;
}

//==================================================================================
// --- 指定した桁の位置の取得処理 ---
//==================================================================================
const Vector3 *CTimer::GetNumberPosition(const int nDigit) const
{ // 範囲外、または生成されていない桁の場合、nullを返す
	if (nDigit < 0 || nDigit >= m_nNumTime) return nullptr;
	if (m_apNumber.at(nDigit) == nullptr) return nullptr;

	return m_apNumber.at(nDigit)->GetPosition();
}

//==================================================================================
// --- 指定した桁のサイズの取得処理 ---
//==================================================================================
const Vector2 *CTimer::GetNumberSize(const int nDigit) const
{ // 範囲外、または生成されていない桁の場合、nullを返す
	if (nDigit < 0 || nDigit >= m_nNumTime) return nullptr;
	if (m_apNumber.at(nDigit) == nullptr) return nullptr;

	return m_apNumber.at(nDigit)->GetSize();
}

//==================================================================================
// --- 指定した桁の値の取得処理 ---
//==================================================================================
int CTimer::GetNumberValue(const int nDigit) const
{ // 範囲外、または生成されていない桁の場合、0を返す
	if (nDigit < 0 || nDigit >= m_nNumTime) return 0;
	if (m_apNumber.at(nDigit) == nullptr) return 0;

	return m_apNumber.at(nDigit)->GetNumber();
}
