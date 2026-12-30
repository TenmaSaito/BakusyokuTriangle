//==================================================================================
// 
// LCD用本クラスのソースファイル [book.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/15
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "lcd/book.h"
#include "core/serviceLocator.h"
#include "core/manager.h"
#include "render/texture.h"
#include "util/util.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view OPEN_ANIM_TEXTUREPATH = "data/TEXTURE/tablet/book/open_close_anim.dds";		// 本の開くアニメ―ションテクスチャ
	constexpr int ANIM_FRAME_COUNT = CManager::SecToFrame(0.05f);		// アニメーションが進むフレームカウント
	constexpr int ANIM_HORIZONTAL = 4;		// アニメーションの横数
	constexpr int ANIM_VERTICAL = 4;		// アニメーションの縦数
	constexpr int OPEN_ANIM_PARTTERN = 8;	// 開くアニメーションの総数
	constexpr int CLOSE_ANIM_PARTTERN = 7;	// 閉じるアニメーションの総数
	constexpr int ANIM_PARTTERN_ALL = OPEN_ANIM_PARTTERN + CLOSE_ANIM_PARTTERN;			// アニメーションの総数
}

//==================================================================================
// --- 生成処理 (位置、サイズ指定) ---
//==================================================================================
CBook *CBook::Create(const Vector3 &pos, const Vector2 &size)
{
	return Util::Create<CBook>(pos, size);
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CBook::CBook(const int nPriority) : CObject2DLcd(nPriority)
{ // タイプを指定
	SetType(TYPE::LCD_BOOK);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CBook::~CBook()
{
}

//==================================================================================
// --- 初期化処理 (位置、サイズ指定) ---
//==================================================================================
HRESULT CBook::Init(const Vector3 &pos, const Vector2 &size)
{ // 親クラスの初期化
	HRESULT hr = CObject2DLcd::Init(pos, size);

	// アニメーションを待機状態に設定
	m_state = STATE::STAY;

	BindTexture(CServiceLocator::GetTexture()->Register(OPEN_ANIM_TEXTUREPATH));

	// UV設定
	constexpr float fAnimX = 1.0f / static_cast<float>(ANIM_HORIZONTAL);
	constexpr float fAnimY = 1.0f / static_cast<float>(ANIM_VERTICAL);
	SetUV(std::array{ Vector2((fAnimX * (m_nParttenAnim % ANIM_HORIZONTAL)), (fAnimY * (m_nParttenAnim / ANIM_HORIZONTAL))),
		Vector2((fAnimX * (m_nParttenAnim % ANIM_HORIZONTAL)) + fAnimX, (fAnimY * (m_nParttenAnim / ANIM_HORIZONTAL))),
		Vector2((fAnimX * (m_nParttenAnim % ANIM_HORIZONTAL)), (fAnimY * (m_nParttenAnim / ANIM_HORIZONTAL)) + fAnimY),
		Vector2((fAnimX * (m_nParttenAnim % ANIM_HORIZONTAL)) + fAnimX, (fAnimY * (m_nParttenAnim / ANIM_HORIZONTAL)) + fAnimY) });
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CBook::Uninit(void)
{ // 親クラスの終了
	CObject2DLcd::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CBook::Update(const ManagerContext::RenderContext &context)
{
	// UV設定
	constexpr float fAnimX = 1.0f / static_cast<float>(ANIM_HORIZONTAL);
	constexpr float fAnimY = 1.0f / static_cast<float>(ANIM_VERTICAL);

	// stateによりアニメーション処理を変更
	switch (m_state)
	{
	case CBook::STATE::OPEN:		// 開くアニメーション
		if ((GetCounterFrame() - m_nStartFrame) % ANIM_FRAME_COUNT == 0)
		{ // アニメーションが進むフレーム数に達した場合
			// UV設定
			SetUV(std::array{ Vector2((fAnimX * (m_nParttenAnim % ANIM_HORIZONTAL)), (fAnimY * (m_nParttenAnim / ANIM_HORIZONTAL))),
				Vector2((fAnimX * (m_nParttenAnim % ANIM_HORIZONTAL)) + fAnimX, (fAnimY * (m_nParttenAnim / ANIM_HORIZONTAL))),
				Vector2((fAnimX * (m_nParttenAnim % ANIM_HORIZONTAL)), (fAnimY * (m_nParttenAnim / ANIM_HORIZONTAL)) + fAnimY),
				Vector2((fAnimX * (m_nParttenAnim % ANIM_HORIZONTAL)) + fAnimX, (fAnimY * (m_nParttenAnim / ANIM_HORIZONTAL)) + fAnimY) });
			
			m_nParttenAnim++;
		}

		if (m_nParttenAnim >= OPEN_ANIM_PARTTERN)
		{ // カウントが超えた場合、状態遷移
			m_state = STATE::STAY;
		}
		break;

	case CBook::STATE::STAY:		// 待機状態
		break;

	case CBook::STATE::CLOSE:		// 閉じるアニメーション
		if ((GetCounterFrame() - m_nStartFrame) % ANIM_FRAME_COUNT == 0)
		{ // アニメーションが進むフレーム数に達した場合
			// UV設定
			SetUV(std::array{ Vector2((fAnimX * (m_nParttenAnim % ANIM_HORIZONTAL)), (fAnimY * (m_nParttenAnim / ANIM_HORIZONTAL))),
				Vector2((fAnimX * (m_nParttenAnim % ANIM_HORIZONTAL)) + fAnimX, (fAnimY * (m_nParttenAnim / ANIM_HORIZONTAL))),
				Vector2((fAnimX * (m_nParttenAnim % ANIM_HORIZONTAL)), (fAnimY * (m_nParttenAnim / ANIM_HORIZONTAL)) + fAnimY),
				Vector2((fAnimX * (m_nParttenAnim % ANIM_HORIZONTAL)) + fAnimX, (fAnimY * (m_nParttenAnim / ANIM_HORIZONTAL)) + fAnimY) });

			m_nParttenAnim++;
		}

		if (m_nParttenAnim >= ANIM_PARTTERN_ALL)
		{ // カウントが超えた場合、状態遷移
			m_state = STATE::STAY;
		}
		break;
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CBook::Draw(const ManagerContext::RenderContext &context)
{ // 親クラスの描画
	CObject2DLcd::Draw(context);
}

//==================================================================================
// --- 本の開くアニメーションの開始処理 ---
//==================================================================================
void CBook::Open(void)
{ // 状態設定
	m_state = STATE::OPEN;
	m_nStartFrame = GetCounterFrame();
	m_nParttenAnim = 0;					// アニメーションパターンの先頭を指定
}

//==================================================================================
// --- 本の閉じるアニメーションの開始処理 ---
//==================================================================================
void CBook::Close(void)
{ // 状態設定
	m_state = STATE::CLOSE;
	m_nStartFrame = GetCounterFrame();
	m_nParttenAnim = OPEN_ANIM_PARTTERN;		// アニメーションが逆再生の為、最後尾を指定
}

//==================================================================================
// --- 検索処理 ---
//==================================================================================
CBook *CBook::Find(void)
{
	return FindAnyObjectByType<CBook>(CObject2DLcd::GetDefaultPriority());
}