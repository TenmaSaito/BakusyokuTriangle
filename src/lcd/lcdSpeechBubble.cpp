//==================================================================================
// 
// LCD用吹き出しクラスのソースファイル [lcdSpeechBubble.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "lcd/lcdSpeechBubble.h"
#include "game/player/player.h"
#include "game/stage/stage.h"
#include "render/texture.h"
#include "core/serviceLocator.h"
#include "util/util.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	const auto NORMAL_TEXT = std::to_array<CLcdSpeechBubble::TextInfo>(		// 通常状態の文字
	{
		{ "data/TEXTURE/tablet/speech/normal000.png", Vector2(242.0f, 28.5f) }
	});
	constexpr int NORMAL_TEXT_NUM = NORMAL_TEXT.size();		// 通常状態の文字の種類数

	const auto SUCCESS_TEXT = std::to_array<CLcdSpeechBubble::TextInfo>(		// 成功状態の文字
	{
		{ "data/TEXTURE/tablet/speech/success000.png", Vector2(111.0f, 29.5f) },
		{ "data/TEXTURE/tablet/speech/success001.png", Vector2(180.0f, 28.0f) }
	});
	constexpr int SUCCESS_TEXT_NUM = SUCCESS_TEXT.size();		// 成功状態の文字の種類数

	const auto FAILED_TEXT = std::to_array<CLcdSpeechBubble::TextInfo>(		// 失敗状態の文字
	{
		{ "data/TEXTURE/tablet/speech/failed000.png", Vector2(240.0f, 28.5f) },
		{ "data/TEXTURE/tablet/speech/failed001.png", Vector2(244.0f, 29.5f) }
	});
	constexpr int FAILED_TEXT_NUM = FAILED_TEXT.size();		// 失敗状態の文字の種類数
	constexpr int TEXTURE_CHANGE_FRAME = 60;		// 文字が通常状態に戻るまでの時間
	const Vector3 TEXT_OFFSET = Vector3(0.0f, 10.0f, 0.0f);		// 吹き出しの中心から文字までのオフセット
}

//==================================================================================
// --- 生成処理 (位置、サイズ指定) ---
//==================================================================================
CLcdSpeechBubble *CLcdSpeechBubble::Create(const CPlayer *pPlayer,
	const Vector3 &offset,
	const Vector2 &size)
{
	return Util::Create<CLcdSpeechBubble>(pPlayer, offset, size);
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CLcdSpeechBubble::CLcdSpeechBubble(const int nPriority) : CObject2DLcd(nPriority)
{ // タイプ指定
	SetType(TYPE::LCD_SPEECHBUBBLE);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CLcdSpeechBubble::~CLcdSpeechBubble()
{
}

//==================================================================================
// --- 初期化処理 (位置、サイズ指定) ---
//==================================================================================
HRESULT CLcdSpeechBubble::Init(const CPlayer *pPlayer,
	const Vector3 &offset,
	const Vector2 &size)
{ // playerに依存する為nullの場合スキップ
	if (pPlayer == nullptr) return E_FAIL;
	m_pPlayer = pPlayer;		// ポインタ保存
	m_offset = offset;			// オフセット保存

	Vector3 pos = VECTOR3_NULL;			// LCD上の位置
	const Vector3 *pPosPlayer = pPlayer->GetPosition();		// プレイヤーの位置
	CStage *pStage = CStage::Find();	// ステージ
	if (pStage == nullptr) return E_FAIL;

	m_stageSize = *pStage->GetSize();		// ステージのサイズ

	// LCD上の位置を計算
	pos.x = (pPosPlayer->x + m_stageSize.x * 0.5f) / m_stageSize.x;
	pos.y = (-pPosPlayer->z + m_stageSize.y * 0.5f) / m_stageSize.y;
	pos.z = 0.0f;

	pos.x *= SCREEN_SIZE.x;
	pos.y *= SCREEN_SIZE.y;

	pos += m_offset;		// オフセット分ずらす

	// 親クラスの初期化
	if (FAILED(CObject2DLcd::Init(pos, size))) return E_FAIL;

	// 文字を生成 (同じ優先順位の為、後から生成した方が手前に描画される)
	m_pText = CObject2DLcd::Create(pos + TEXT_OFFSET, size);
	if (m_pText == nullptr) return E_FAIL;
	m_pText->SetDisp(false);		// 更新でプレイヤーの状態に合わせるまでは表示しない

	// 通常状態の文字を設定
	SetText(NORMAL_TEXT[rand() % NORMAL_TEXT_NUM]);
	m_bNormal = true;
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CLcdSpeechBubble::Uninit(void)
{ // 参照を外す
	m_pPlayer = nullptr;

	// 文字の破棄
	SafeUninit(m_pText);

	// 親クラスの終了
	CObject2DLcd::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CLcdSpeechBubble::Update(const ManagerContext::RenderContext &context)
{ 
	Vector3 pos = VECTOR3_NULL;			// LCD上の位置
	const Vector3 *pPosPlayer = m_pPlayer->GetPosition();		// プレイヤーの位置

	// LCD上の位置を計算
	pos.x = (pPosPlayer->x + m_stageSize.x * 0.5f) / m_stageSize.x;
	pos.y = (-pPosPlayer->z + m_stageSize.y * 0.5f) / m_stageSize.y;
	pos.z = 0.0f;

	pos.x *= SCREEN_SIZE.x;
	pos.y *= SCREEN_SIZE.y;

	pos += m_offset;		// オフセット分ずらす

	// 位置を適用
	SetPosition(pos);

	if (m_pText != nullptr)
	{ // 文字を吹き出しに追従させ、表示状態もプレイヤーに合わせる
		m_pText->SetPosition(pos + TEXT_OFFSET);
		m_pText->SetDisp(m_pPlayer->IsEnable());
	}

	// 通常状態もしくはまだ文字を戻すフレームではないならスキップ
	if (m_bNormal == true || GetCounterFrame() - m_nFrameDirector < TEXTURE_CHANGE_FRAME) return;

	// 通常状態に戻す
	SetText(NORMAL_TEXT[rand() % NORMAL_TEXT_NUM]);
	m_bNormal = true;
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CLcdSpeechBubble::Draw(const ManagerContext::RenderContext &context)
{ // プレイヤーが有効でなければ描画しない
	if (m_pPlayer != nullptr && m_pPlayer->IsEnable() == false) return;

	// 親クラスの描画
	CObject2DLcd::Draw(context);
}

//==================================================================================
// --- 文字の設定処理 ---
//==================================================================================
void CLcdSpeechBubble::SetText(const TextInfo &info)
{ // 文字が無ければスキップ
	if (m_pText == nullptr) return;

	// テクスチャと、それに合わせたサイズを適用
	m_pText->BindTexture(CServiceLocator::GetTexture()->Register(info.sPath));
	m_pText->SetSize(info.size);
}

//==================================================================================
// --- 成功時処理 ---
//==================================================================================
void CLcdSpeechBubble::Success(void)
{ // ランダムで成功時の文字を指定
	m_nFrameDirector = GetCounterFrame();		// フレーム保存
	SetText(SUCCESS_TEXT[rand() % SUCCESS_TEXT_NUM]);
	m_bNormal = false;
}

//==================================================================================
// --- 失敗時処理 ---
//==================================================================================
void CLcdSpeechBubble::Failed(void)
{ // ランダムで失敗時の文字を指定
	m_nFrameDirector = GetCounterFrame();		// フレーム保存
	SetText(FAILED_TEXT[rand() % FAILED_TEXT_NUM]);
	m_bNormal = false;
}