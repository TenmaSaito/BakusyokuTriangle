//==================================================================================
// 
// カーソルクラスのソースファイル [cursor.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/14
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "lcd/cursor.h"
#include "game/player/player.h"
#include "game/item/mealManager.h"
#include "game/item/item.h"
#include "core/serviceLocator.h"
#include "render/texture.h"
#include "math/vec2math.h"
#include "math/vec3math.h"
#include "lcd/dashedLine.h"
#include "util/util.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	const Vector2 CURSOR_SIZE = Vector2(75.0f, 75.0f);		// カーソルのサイズ
	constexpr std::string_view CURSOR_TEXTUREPATH = "data/TEXTURE/tablet/finger.png";		// カーソルのテクスチャ
	constexpr float CURSOR_SPEED = 0.1f;		// 前後に動く速度
	constexpr float CURSOR_MOVELENGTH = 0.0f;	// 前後に動く距離
	constexpr float CURSOR_OFFSET = -125.0f;	// オフセット
}

//==================================================================================
// --- 生成処理 (位置、サイズ指定) ---
//==================================================================================
CCursor *CCursor::Create(const CPlayer *pPlayer,
	const CMealManager *pMealManager,
	const Vector2 &stageSize)
{
	return Util::Create<CCursor>(pPlayer, pMealManager, stageSize);
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CCursor::CCursor(const int nPriority) : CObject2DLcd(nPriority)
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CCursor::~CCursor()
{
}

//==================================================================================
// --- 初期化処理 (位置、サイズ指定) ---
//==================================================================================
HRESULT CCursor::Init(const CPlayer *pPlayer,
	const CMealManager *pMealManager,
	const Vector2 &stageSize)
{ // null参照防止
	if (pPlayer == nullptr || pMealManager == nullptr) return E_POINTER;

	// LCD画面上の座標を計算 (pos -> ScreenSize)
	Vector2 v = Vector2((pPlayer->GetPosition()->x + stageSize.x * 0.5f) / stageSize.x, (-pPlayer->GetPosition()->z + stageSize.y * 0.5f) / stageSize.y);
	Vector2 s = SCREEN_SIZE;
	Vector3 pos = Vector3(v.x * s.x, v.y * s.y, 0.0f);		// 座標

	// 各引数保存
	m_pPlayer = pPlayer;
	if (m_pPlayer) m_pPlayer->AddObserver(this);

	m_pMealManager = pMealManager;
	if (m_pMealManager) m_pMealManager->AddObserver(this);

	m_stageSize = stageSize;

	// 親クラスの初期化
	HRESULT hr = CObject2DLcd::Init(pos, CURSOR_SIZE);
	if (SUCCEEDED(hr))
	{ // 初期化成功時、テクスチャを紐づけ
		BindTexture(static_cast<int>(CTexture::TYPE::TRIANGLE));
		SetColor(Color(0.0f, 0.0f, 0.0f, 1.0f));
	}

	// 破線を生成
	m_pDashedLine = CDashedLine::Create(SCREEN_MIDDLE, VECTOR3_NULL, Vector2(10.0f, 10.0f));
	if (m_pDashedLine) m_pDashedLine->AddObserver(this);
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CCursor::Uninit(void)
{ 
	if (m_pPlayer != nullptr)
	{ // プレイヤーの監視を終了する
		m_pPlayer->RemoveObserver(this);
		m_pPlayer = nullptr;
	}

	if (m_pMealManager != nullptr)
	{ // 食べ物マネージャーの監視を終了する
		m_pMealManager->RemoveObserver(this);
		m_pMealManager = nullptr;
	}

	if (m_pDashedLine != nullptr)
	{ // 破線の監視を終了する
		m_pDashedLine->RemoveObserver(this);
		m_pDashedLine->Uninit();
		m_pDashedLine = nullptr;
	}
	
	// 親クラスの終了
	CObject2DLcd::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CCursor::Update(const ManagerContext::RenderContext &context)
{ // null参照防止
	if (Util::IsAnyNullptr(m_pPlayer, m_pMealManager, m_pDashedLine)) return;

	Vector3 posPlayer = *m_pPlayer->GetPosition();			// プレイヤーの座標

	// 一番近い次に取るべきアイテムの方向を取得
	auto &vpItem = m_pMealManager->GetItems();		// 現存するアイテムの配列
	CItem::TYPE nextType = static_cast<CItem::TYPE>(m_pMealManager->GetNextType());		// 次に取得するべきアイテムタイプ
	const CItem *pNearestItem = nullptr;		// 最も近いアイテム
	float fLengthMin = 10000.0f;				// 最短距離
	float fAngle = 0.0f;		// 向き
	Vector3 vecToItem;			// アイテムへのベクトル
	Vector3 posItem;			// アイテムの位置
	
	for (const auto &pItem : vpItem)
	{ // アイテムのタイプが異なる場合スキップ
		if (pItem == nullptr) continue;
		if (pItem->GetItemType() != nextType) continue;

		// プレイヤーへの長さを計算
		Vector3 length = *pItem->GetPosition() - posPlayer;
		float fLength = D3DXVec3Length(&length);
		if (fLength < fLengthMin)
		{ // 最短距離だった場合保存
			fLengthMin = fLength;
			pNearestItem = pItem;

			// ベクトルと角度を計算
			fAngle = -Vec2::Direction(Vec3::ToVector2(posPlayer, Vec3::Axis::Y),
				Vec3::ToVector2(*pItem->GetPosition(), Vec3::Axis::Y)) + PI;
			D3DXVec3Normalize(&vecToItem, &length);
			posItem = *pItem->GetPosition();
		}
	}

	if (pNearestItem != nullptr)
	{ // 最も近いアイテムが存在するなら
		// LCD画面上の座標を計算
		Vector3 posCursor = posItem + vecToItem * (CURSOR_OFFSET + CURSOR_MOVELENGTH * ((sinf(m_fSin) * 0.5f) + 0.5f));		// アイテム座標をその方向に向かって押し出す
		Vector2 v = Vector2((posCursor.x + m_stageSize.x * 0.5f) / m_stageSize.x, (-posCursor.z + m_stageSize.y * 0.5f) / m_stageSize.y);
		Vector2 s = SCREEN_SIZE;
		Vector3 pos = Vector3(v.x * s.x, v.y * s.y, 0.0f);		// LCD上の座標

		// 位置と角度を適用
		SetRotation(Vector3(0.0f, fAngle, 0.0f));
		SetPosition(pos);

		// 終点更新
		m_pDashedLine->SetEnd(pos);
	}

	if (m_pDashedLine != nullptr)
	{ // 破線を更新
		Vector2 v = Vector2((posPlayer.x + m_stageSize.x * 0.5f) / m_stageSize.x, (-posPlayer.z + m_stageSize.y * 0.5f) / m_stageSize.y);
		Vector2 s = SCREEN_SIZE;
		Vector3 pos = Vector3(v.x * s.x, v.y * s.y, 0.0f);		// LCD上の座標

		// 始点更新
		m_pDashedLine->SetStart(pos);
	}

	m_fSin += CURSOR_SPEED;		// 角度を増加
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CCursor::Draw(const ManagerContext::RenderContext &context)
{ // 親クラスの描画
	CObject2DLcd::Draw(context);
}

//==================================================================================
// --- 通知処理 ---
//==================================================================================
void CCursor::Notified(const CObject *pSender, std::string_view message, const std::any &args)
{ // 死亡以外だったらスキップ
	if (message != NOTIFY_WHEN_DEATH) return;

	if (pSender == m_pPlayer) m_pPlayer = nullptr;
	else if (pSender == m_pMealManager) m_pMealManager = nullptr;
	else if (pSender == m_pDashedLine) m_pDashedLine = nullptr;
}