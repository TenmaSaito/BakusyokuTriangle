//==================================================================================
// 
// アイテムアイコンクラスのソースファイル [itemIcon.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/12
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/item/itemIcon.h"
#include "core/serviceLocator.h"
#include "core/manager.h"
#include "render/texture.h"
#include "game/lcd/lcdScreenEffect.h"
#include "util/util.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	const Vector2 ICON_SIZE = Vector2(150.0f, 150.0f);		// アイコンのサイズ
	constexpr std::string_view FOOD_ICON_PATH[CItem::ConvertToArrayIndex(CItem::TYPE::MAX)] =		// 各食べ物のアイコン
	{
		"data/TEXTURE/tablet/icon_rice.png",			// 米アイコン
		"data/TEXTURE/tablet/icon_sidedish.png",		// おかずアイコン
		"data/TEXTURE/tablet/icon_misosoup.png",		// 味噌汁アイコン
	};
	constexpr std::string_view RIPPLE_TEXTUREPATH = "data/TEXTURE/effect/effect104.png";		// 波紋のテクスチャ
	constexpr int RIPPLE_SPAWN_FRAME = CManager::SecToFrame(1);		// 波紋の出現フレーム間隔
	constexpr int RIPPLE_LIFE = CManager::SecToFrame(0.5f);			// 波紋の寿命
	constexpr float RIPPLE_EXPANSION_SPEED = 0.1f;		// 波紋の追加拡大率 (1.0f + X)
}

//==================================================================================
// --- 生成処理 (位置、サイズ指定) ---
//==================================================================================
CItemIcon *CItemIcon::Create(const Vector3 &pos, CItem::TYPE type)
{
	return Util::Create<CItemIcon>(pos, type);
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CItemIcon::CItemIcon(const int nPriority) : CObject2DLcd(nPriority)
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CItemIcon::~CItemIcon()
{
}

//==================================================================================
// --- 初期化処理 (位置、サイズ指定) ---
//==================================================================================
HRESULT CItemIcon::Init(const Vector3 &pos, CItem::TYPE type)
{ // 親クラスの初期化
	HRESULT hr = S_OK;		// 処理結果

	// 初期化
	hr = CObject2DLcd::Init(pos, ICON_SIZE);
	if (SUCCEEDED(hr))
	{ // 初期化成功時、テクスチャを紐づけ
		BindTexture(CServiceLocator::GetTexture()->Register(FOOD_ICON_PATH[CItem::ConvertToArrayIndex(type)]));
	}
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CItemIcon::Uninit(void)
{ // 親クラスの終了
	CObject2DLcd::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CItemIcon::Update(const ManagerContext::RenderContext &context)
{
	if (GetCounterFrame() % RIPPLE_SPAWN_FRAME == 0)
	{ // 波紋を出現させ、場所を教える
		CLcdScreenEffect *pRipple = CLcdScreenEffect::Create(GetPosition(), GetSize(), RIPPLE_LIFE, RIPPLE_EXPANSION_SPEED);
		pRipple->BindTexture(context.pTexture->Register(RIPPLE_TEXTUREPATH));
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CItemIcon::Draw(const ManagerContext::RenderContext &context)
{ // 親クラスの描画
	CObject2DLcd::Draw(context);
}
