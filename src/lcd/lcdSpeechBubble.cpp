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
#include "util/util.h"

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
	return CObject2DLcd::Init(pos, size);
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CLcdSpeechBubble::Uninit(void)
{ // 参照を外す
	m_pPlayer = nullptr;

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
