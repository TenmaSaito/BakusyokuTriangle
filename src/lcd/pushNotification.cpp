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
CPushNotification *CPushNotification::Create(const NOTIFY notify, const Vector3 &pos, const Vector2 &size)
{
	return Util::Create<CPushNotification>(notify, pos, size);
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
HRESULT CPushNotification::Init(const NOTIFY notify, const Vector3 &pos, const Vector2 &size)
{ // 親クラスの初期化
	HRESULT hr = CObject2DLcd::Init(pos, size);
	m_posSpawn = pos;

	// タイプ別でテクスチャを指定
	BindTexture(CServiceLocator::GetTexture()->Register(NOTIFY_TEXTUREPATH[static_cast<int>(notify)]));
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
	{ // まだ降りきっていない場合
		float fTime = NOTIFY_MOVE_PER_FRAME * GetCounterFrame();		// 割合
		float fValue = POS_DOWN_LENGTH * fTime;		// 増加するY軸の大きさ
		SetPosition(Vector3(m_posSpawn.x, m_posSpawn.y + fValue, 0.0f));
		if (fTime >= 1.0f)
		{ // 割合が1.0fに達したら、待機開始
			m_nDownedFrame = GetCounterFrame();		// 待機開始したフレームを保存
		}
		return;
	}

	// 待機中ならスキップ
	if (GetCounterFrame() - m_nDownedFrame < NOTIFY_WAIT_FRAME) return;

	int nFrame = GetCounterFrame() - m_nDownedFrame - NOTIFY_WAIT_FRAME;		// 減少し始めてから経過したフレーム
	float fTime = NOTIFY_MOVE_PER_FRAME * nFrame;		// 割合
	float fValue = POS_DOWN_LENGTH - (POS_DOWN_LENGTH * fTime);		// Y座標の増加値
	SetPosition(Vector3(m_posSpawn.x, m_posSpawn.y + fValue, 0.0f));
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
