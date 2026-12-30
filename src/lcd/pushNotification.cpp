//==================================================================================
// 
// LCD用プッシュ通知クラスのソースファイル [pushNotification.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/21
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "lcd/pushNotification.h"
#include "core/serviceLocator.h"
#include "render/texture.h"
#include "sound/sound.h"
#include "util/util.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view NOTIFY_TEXTUREPATH[static_cast<int>(CPushNotification::NOTIFY::MAX)] =		// 各通知のテクスチャパス
	{
		"data/TEXTURE/tablet/notify/WaitForServerConnect.png",		// 接続中
		"data/TEXTURE/tablet/notify/SuccessForConnected.png",		// 接続成功
		"data/TEXTURE/tablet/notify/ErrorForUnconnected.png"		// 接続失敗
	};

	constexpr int NOTIFY_WAIT_FRAME = 90;			// 通知が待機するフレーム
	constexpr int NOTIFY_MOVE_FRAME = 20;			// 通知が移動する合計フレーム
	constexpr float NOTIFY_MOVE_PER_FRAME = 1.0f / NOTIFY_MOVE_FRAME;			// 1フレームに増減する割合
	constexpr float POS_DOWN_LENGTH = 200.0f;		// 下に下がる大きさ
}

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CPushNotification *CPushNotification::Create(const NOTIFY notify, 
	const Vector3 &pos,
	const Vector2 &size,
	const float fDown)
{
	return Util::Create<CPushNotification>(notify, pos, size, fDown);
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CPushNotification::CPushNotification(const int nPriority) : CObject2DLcd(nPriority)
{ // タイプ指定
	SetType(TYPE::LCD_PUSHNOTIFICATION);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CPushNotification::~CPushNotification()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CPushNotification::Init(const NOTIFY notify,
	const Vector3 &pos,
	const Vector2 &size,
	const float fDown)
{ // 親クラスの初期化
	HRESULT hr = CObject2DLcd::Init(pos, size);
	m_posSpawn = pos;
	m_fDown = fDown;

	// タイプ別でテクスチャを指定
	BindTexture(CServiceLocator::GetTexture()->Register(NOTIFY_TEXTUREPATH[static_cast<int>(notify)]));
	SetAlpha(0.0f);

	// 通知音を再生
	CServiceLocator::GetSound()->Play(CSound::LABEL::SE_NOTIFY);
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CPushNotification::Uninit(void)
{ // 親クラスの終了
	CObject2DLcd::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CPushNotification::Update(const ManagerContext::RenderContext &context)
{ 
	if (m_nDownedFrame == 0)
	{ // まだ降りきっていない場合、降ろしつつ不透明にする
		float fTime = NOTIFY_MOVE_PER_FRAME * GetCounterFrame();		// 割合
		float fValue = m_fDown * fTime;				// 増加するY軸の大きさ
		SetPosition(Vector3(m_posSpawn.x, m_posSpawn.y + fValue, 0.0f));
		SetAlpha(fTime);
		if (fTime >= 1.0f)
		{ // 割合が1.0fに達したら、待機開始
			m_nDownedFrame = GetCounterFrame();		// 待機開始したフレームを保存
		}
		return;
	}

	// 待機中ならスキップ
	if (GetCounterFrame() - m_nDownedFrame < NOTIFY_WAIT_FRAME) return;

	// まだ登り切っていない場合、上に上げつつ透明にする
	int nFrame = GetCounterFrame() - m_nDownedFrame - NOTIFY_WAIT_FRAME;		// 減少し始めてから経過したフレーム
	float fTime = NOTIFY_MOVE_PER_FRAME * nFrame;		// 割合
	float fValue = m_fDown - (m_fDown * fTime);			// Y座標の増加値
	SetPosition(Vector3(m_posSpawn.x, m_posSpawn.y + fValue, 0.0f));
	SetAlpha(1.0f - fTime);
	if (fTime >= 1.0f)
	{ // 割合が1.0fに達したら、終了
		Uninit();
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CPushNotification::Draw(const ManagerContext::RenderContext &context)
{ // 親クラスの描画
	CObject2DLcd::Draw(context);
}
